#include "WinHotel.h"
#include "wxExcelManipulator.h"
#include "HabitacionSuite.h"
#include "HabitacionCompartida.h"
#include "OptimizadorReservas.h"

#include <wx/msgdlg.h>
#include <wx/filedlg.h>
#include <wx/buffer.h>
#include <wx/datetime.h>
#include <wx/image.h>
#include <wx/mstream.h>
#include "splash.h"

#include <algorithm>
#include <cstring>
#include <fstream>
#include <iomanip>

namespace {
	wxString TipoHabitacionAString(TipoHabitacion tipo) {
		switch (tipo) {
			case TipoHabitacion::Suite:      return "Suite";
			case TipoHabitacion::Compartida: return "Compartida";
			default:                         return "Estandar";
		}
	}

	// El combo de filtros de estadisticas usa: 0=Todas, 1=Estandar, 2=Suite, 3=Compartida
	wxString FiltroNombre(int filtro) {
		switch (filtro) {
			case 1: return "Estandar";
			case 2: return "Suite";
			case 3: return "Compartida";
			default: return "Todas";
		}
	}

	bool CoincideFiltroTipo(Habitacion* h, int filtro) {
		if (filtro <= 0) return true;
		return static_cast<int>(h->Tipo()) == filtro - 1;
	}

	FiltroTipoHabitacion FiltroDesdeCombo(int filtro) {
		switch (filtro) {
			case 1: return FiltroTipoHabitacion::Estandar;
			case 2: return FiltroTipoHabitacion::Suite;
			case 3: return FiltroTipoHabitacion::Compartida;
			default: return FiltroTipoHabitacion::Todas;
		}
	}

	bool LeerUInt(wxTextEntry* control, unsigned int& valor) {
		unsigned long tmp = 0;
		if (!control->GetValue().ToULong(&tmp)) return false;
		valor = static_cast<unsigned int>(tmp);
		return true;
	}

	bool LeerFloat(wxTextCtrl* control, float& valor) {
		double tmp = 0.0;
		if (!control->GetValue().ToDouble(&tmp)) return false;
		valor = static_cast<float>(tmp);
		return true;
	}

	bool LeerNumeroDeFila(wxGrid* grid, int fila, unsigned int& numero) {
		if (fila < 0 || fila >= grid->GetNumberRows()) return false;
		unsigned long tmp = 0;
		if (!grid->GetCellValue(fila, 0).ToULong(&tmp)) return false;
		numero = static_cast<unsigned int>(tmp);
		return true;
	}

	int FilaSeleccionada(wxGrid* grid) {
		wxArrayInt filas = grid->GetSelectedRows();
		if (filas.IsEmpty()) return -1;
		return filas[0];
	}

	// Lee un char[] fijo sin pasarse del tamano (por si el archivo trae datos viejos).
	wxString TextoFijo(const char* texto, size_t tam) {
		size_t len = 0;
		while (len < tam && texto[len] != '\0') ++len;
		return wxString::FromUTF8(texto, len);
	}

	// Copia un wxString a un campo de Huesped, controlando el tamano.
	bool AsignarTextoHuesped(Huesped& huesped,
	                         bool (Huesped::*setter)(const std::string&),
	                         const wxString& valor, const wxString& campo, wxString& error) {
		wxScopedCharBuffer utf8 = valor.utf8_str();
		if (!(huesped.*setter)(std::string(utf8.data(), utf8.length()))) {
			error = wxString::Format("%s no puede superar %u caracteres.",
			                         campo.c_str(),
			                         static_cast<unsigned int>(Huesped::LONGITUD_TEXTO - 1));
			return false;
		}
		return true;
	}

	// Lee los controles del formulario y crea la habitacion correcta segun el tipo.
	// Devuelve false sin tocar 'nueva' si hay datos invalidos.
	bool ConstruirHabitacion(unsigned int numero,
	                         wxTextCtrl* txtPiso, wxTextCtrl* txtCapacidad, wxTextCtrl* txtPrecio,
	                         wxChoice* choiceTipo, wxCheckBox* chkDisponible,
	                         wxCheckBox* chkPremium, wxTextCtrl* txtInteres,
	                         Habitacion*& nueva, wxString& error) {
		unsigned int piso = 0;
		unsigned int capacidad = 0;
		float precio = 0.0f;

		if (!LeerUInt(txtPiso, piso)) {
			error = wxString::FromUTF8("El piso debe ser un número entero.");
			return false;
		}
		if (!LeerUInt(txtCapacidad, capacidad)) {
			error = wxString::FromUTF8("La capacidad debe ser un número entero.");
			return false;
		}
		if (!LeerFloat(txtPrecio, precio)) {
			error = wxString::FromUTF8("El precio debe ser un número válido.");
			return false;
		}

		int tipo = choiceTipo->GetSelection();
		if (tipo < 0) tipo = 0;
		bool disponible = chkDisponible->GetValue();

		if (tipo == 1) {
			bool premium = chkPremium->GetValue();
			float interes = 0.0f;
			if (premium && !LeerFloat(txtInteres, interes)) {
				error = wxString::FromUTF8("El interés de la suite debe ser un número.");
				return false;
			}
			nueva = new HabitacionSuite(numero, piso, capacidad, precio, disponible, premium, interes);
		} else if (tipo == 2) {
			nueva = new HabitacionCompartida(numero, piso, capacidad, precio, disponible);
		} else {
			nueva = new Habitacion(numero, piso, capacidad, precio, disponible);
		}

		return true;
	}

	wxString FechaAStringCorta(const Fecha& f) {
		return wxString::Format("%02u/%02u/%04u", f.getDia(), f.getMes(), f.getAnio());
	}

	bool EstadiaIncluyeHuesped(const Estadia& e, const Huesped& h) {
		for (unsigned int dni : e.getDnisHuespedes()) {
			if (dni == h.getDni()) return true;
		}

		// Compatibilidad con estadias anteriores, que solo guardaban nombres.
		if (!e.getDnisHuespedes().empty()) return false;

		std::string completo = std::string(
			TextoFijo(h.getNombre(), Huesped::LONGITUD_TEXTO).utf8_str());
		completo += " ";
		completo += std::string(
			TextoFijo(h.getApellido(), Huesped::LONGITUD_TEXTO).utf8_str());

		for (const std::string& nombre : e.getNombresHuespedes()) {
			if (nombre == completo) return true;
		}
		return false;
	}

	class DialogCheckIn : public CheckInDialog {
	public:
		DialogCheckIn(wxWindow* parent, const Reserva& reserva,
		              const GestorHotel& gestor)
			: CheckInDialog(parent), m_gestor(&gestor), m_confirmado(false) {
			m_staticText81->SetLabel(wxString::Format(
				"Check-in: Habitacion %u, %u persona(s), %u noche(s). "
				"Registre los datos de todas las personas hospedadas:",
				reserva.getNumeroHabitacion(), reserva.getCantidadHuespedes(),
				reserva.CalcularNoches()));
			m_staticText81->Wrap(720);

			wxSizer* sizer = m_scrolledWindow1->GetSizer();
			wxFlexGridSizer* grid = new wxFlexGridSizer(0, 5, 4, 6);
			grid->AddGrowableCol(2, 1);
			grid->AddGrowableCol(3, 1);
			grid->AddGrowableCol(4, 1);

			const char* encabezados[] = {"N", "DNI", "Nombre", "Apellido", "Correo"};
			for (int c = 0; c < 5; ++c) {
				wxStaticText* etiqueta = new wxStaticText(
					m_scrolledWindow1, wxID_ANY, wxString::FromUTF8(encabezados[c]));
				wxFont fuente = etiqueta->GetFont();
				fuente.SetWeight(wxFONTWEIGHT_BOLD);
				etiqueta->SetFont(fuente);
				grid->Add(etiqueta, 0, wxALIGN_CENTER_VERTICAL | wxALL, 2);
			}

			for (unsigned int i = 0; i < reserva.getCantidadHuespedes(); ++i) {
				wxStaticText* numero = new wxStaticText(
					m_scrolledWindow1, wxID_ANY, wxString::Format("%u", i + 1));
				wxTextCtrl* dni = new wxTextCtrl(m_scrolledWindow1, wxID_ANY);
				wxTextCtrl* nombre = new wxTextCtrl(m_scrolledWindow1, wxID_ANY);
				wxTextCtrl* apellido = new wxTextCtrl(m_scrolledWindow1, wxID_ANY);
				wxTextCtrl* correo = new wxTextCtrl(m_scrolledWindow1, wxID_ANY);

				if (i == 0) {
					dni->ChangeValue(wxString::Format("%u", reserva.getDniResponsable()));
					dni->SetToolTip(
						"DNI del titular de la reserva; puede reemplazarlo si el titular no se hospeda");
				}

				size_t fila = m_txtDnis.size();
				dni->Bind(wxEVT_KILL_FOCUS, [this, fila](wxFocusEvent& e) {
					AutocompletarFila(fila);
					e.Skip();
				});

				grid->Add(numero, 0, wxALIGN_CENTER_VERTICAL | wxALL, 2);
				grid->Add(dni, 0, wxEXPAND | wxALL, 2);
				grid->Add(nombre, 1, wxEXPAND | wxALL, 2);
				grid->Add(apellido, 1, wxEXPAND | wxALL, 2);
				grid->Add(correo, 1, wxEXPAND | wxALL, 2);

				m_txtDnis.push_back(dni);
				m_txtNombres.push_back(nombre);
				m_txtApellidos.push_back(apellido);
				m_txtCorreos.push_back(correo);
			}

			sizer->Add(grid, 0, wxEXPAND | wxALL, 4);

			m_button30->SetLabel("Registrar check-in");
			m_button30->Bind(wxEVT_COMMAND_BUTTON_CLICKED, &DialogCheckIn::OnConfirmar, this);

			m_scrolledWindow1->SetScrollRate(10, 10);
			m_scrolledWindow1->Layout();
			m_scrolledWindow1->FitInside();
			SetMinSize(wxSize(760, 420));
			SetSize(wxSize(820, 480));
			Layout();
			Centre();
			if (!m_txtDnis.empty()) {
				m_txtDnis[0]->SetFocus();
			}
		}

		bool confirmado() const { return m_confirmado; }
		const std::vector<Huesped>& huespedes() const { return m_huespedes; }

	private:
		void AutocompletarFila(size_t fila) {
			if (fila >= m_txtDnis.size() || m_gestor == nullptr) return;

			unsigned int dni = 0;
			if (!LeerUInt(m_txtDnis[fila], dni)) return;

			const Huesped* h = m_gestor->BuscarHuesped(dni);
			if (h == nullptr) return;

			wxString nombre = m_txtNombres[fila]->GetValue();
			nombre.Trim(true).Trim(false);
			if (nombre.IsEmpty()) {
				m_txtNombres[fila]->ChangeValue(
					TextoFijo(h->getNombre(), Huesped::LONGITUD_TEXTO));
			}

			wxString apellido = m_txtApellidos[fila]->GetValue();
			apellido.Trim(true).Trim(false);
			if (apellido.IsEmpty()) {
				m_txtApellidos[fila]->ChangeValue(
					TextoFijo(h->getApellido(), Huesped::LONGITUD_TEXTO));
			}

			wxString correo = m_txtCorreos[fila]->GetValue();
			correo.Trim(true).Trim(false);
			if (correo.IsEmpty()) {
				m_txtCorreos[fila]->ChangeValue(
					TextoFijo(h->getCorreoElectronico(), Huesped::LONGITUD_TEXTO));
			}
		}

		void OnConfirmar(wxCommandEvent&) {
			std::set<unsigned int> dnis;
			std::vector<Huesped> huespedes;

			for (size_t i = 0; i < m_txtDnis.size(); ++i) {
				unsigned int dni = 0;
				if (!LeerUInt(m_txtDnis[i], dni) || dni == 0) {
					wxMessageBox(wxString::Format(
						"Ingrese un DNI valido para la persona %u.", i + 1),
						"Check In", wxOK | wxICON_WARNING, this);
					return;
				}
				if (!dnis.insert(dni).second) {
					wxMessageBox(wxString::Format("El DNI %u esta repetido.", dni),
					             "Check In", wxOK | wxICON_WARNING, this);
					return;
				}

				wxString nombre = m_txtNombres[i]->GetValue();
				nombre.Trim(true).Trim(false);
				wxString apellido = m_txtApellidos[i]->GetValue();
				apellido.Trim(true).Trim(false);
				wxString correo = m_txtCorreos[i]->GetValue();
				correo.Trim(true).Trim(false);

				if (nombre.IsEmpty() || apellido.IsEmpty()) {
					wxMessageBox(wxString::Format(
						"Ingrese nombre y apellido para la persona %u.", i + 1),
						"Check In", wxOK | wxICON_WARNING, this);
					return;
				}

				Huesped h = Huesped();
				h.setDni(dni);
				wxString error;
				if (!AsignarTextoHuesped(h, &Huesped::setNombre, nombre, "Nombre", error) ||
				    !AsignarTextoHuesped(h, &Huesped::setApellido, apellido, "Apellido", error) ||
				    !AsignarTextoHuesped(h, &Huesped::setCorreoElectronico,
				                        correo, "Correo", error)) {
					wxMessageBox(error, "Check In", wxOK | wxICON_WARNING, this);
					return;
				}
				huespedes.push_back(h);
			}

			m_huespedes = huespedes;
			m_confirmado = true;
			EndModal(wxID_OK);
		}

		const GestorHotel* m_gestor;
		std::vector<wxTextCtrl*> m_txtDnis;
		std::vector<wxTextCtrl*> m_txtNombres;
		std::vector<wxTextCtrl*> m_txtApellidos;
		std::vector<wxTextCtrl*> m_txtCorreos;
		std::vector<Huesped> m_huespedes;
		bool m_confirmado;
	};

	class DialogPago : public PagoDialog {
	public:
		DialogPago(wxWindow* parent, const Reserva& reserva, float pagado,
		           const GestorHotel& gestor, const FechaHora& ahora)
			: PagoDialog(parent), m_monto(0.0f),
			  m_metodo(MetodoPago::Efectivo), m_confirmado(false) {
			GestorHotel::DesglosePago d = gestor.CalcularDesglosePago(reserva.getIdReserva(), ahora);

			wxString info = wxString::Format(
				"Reserva: Habitacion %u, DNI %u.\nTotal base: $%.2f. Cargos extra: $%.2f. "
				"Total con extras: $%.2f. Pagado: $%.2f. Saldo pendiente: $%.2f.",
				reserva.getNumeroHabitacion(), reserva.getDniResponsable(),
				d.totalBase, d.cargosExtra, d.totalConExtras, pagado, d.pendiente);
			m_staticTextPagoInfo->SetLabel(info);
			m_staticTextPagoInfo->Wrap(480);

			if (d.pendiente > 0.0f) {
				m_txtPagoMonto->SetValue(wxString::Format("%.2f", d.pendiente));
			} else {
				m_txtPagoMonto->SetValue("0.00");
			}
			m_choicePagoMetodo->SetSelection(0);

			m_buttonPagoConfirmar->SetLabel("Registrar pago");
			m_buttonPagoConfirmar->SetDefault();
			m_txtPagoMonto->SetFocus();
			m_txtPagoMonto->SelectAll();
			m_buttonPagoConfirmar->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
			                            &DialogPago::OnConfirmar, this);
			m_buttonPagoCancelar->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
			                          &DialogPago::OnCancelar, this);

			SetMinSize(wxSize(520, 310));
			Layout();
			Fit();
			Centre();
		}

		bool confirmado() const { return m_confirmado; }
		float monto() const { return m_monto; }
		MetodoPago metodo() const { return m_metodo; }

	private:
		void OnConfirmar(wxCommandEvent&) {
			float monto = 0.0f;
			if (!LeerFloat(m_txtPagoMonto, monto)) {
				wxMessageBox("Ingrese un monto valido.", "Pagar",
				             wxOK | wxICON_WARNING, this);
				return;
			}
			if (monto == 0.0f) {
				wxMessageBox("El monto no puede ser cero.", "Pagar",
				             wxOK | wxICON_WARNING, this);
				return;
			}

			int seleccion = m_choicePagoMetodo->GetSelection();
			switch (seleccion) {
				case 1:  m_metodo = MetodoPago::Tarjeta; break;
				case 2:  m_metodo = MetodoPago::Transferencia; break;
				case 3:  m_metodo = MetodoPago::Otro; break;
				default: m_metodo = MetodoPago::Efectivo; break;
			}

			m_monto = monto;
			m_confirmado = true;
			EndModal(wxID_OK);
		}

		void OnCancelar(wxCommandEvent&) {
			EndModal(wxID_CANCEL);
		}

		float m_monto;
		MetodoPago m_metodo;
		bool m_confirmado;
	};


}

WinHotel::WinHotel(wxWindow* parent, Sesion& sesion) : winPrincipal(parent), m_sesion(sesion) {
	m_filtroRangoActivo = false;
	m_simuladorIniciado = false;
	m_actualizandoDni = false;
	m_verificandoVencimientos = false;
	m_timerSimulador = nullptr;

	ConfigurarGrids();
	InicializarFiltroFechas();
	CargarDatosIniciales();
	Centre();

	btnResOpciones->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
						 wxCommandEventHandler(WinHotel::OnOpcionesReserva), this);
	btnResPagar->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
					 wxCommandEventHandler(WinHotel::OnRegistrarPago), this);

	// --- Simulador de tiempo ---
	m_timerSimulador = new wxTimer(this, 99002);
	Bind(wxEVT_TIMER, &WinHotel::OnTimerSimulador, this, 99002);
	m_timerSimulador->Start(1000);
	m_simulador.SetTickCallback([this](const FechaHora& ahora, void* usuario) {
		ActualizarRelojSimulado();
		VerificarVencimientosReservas();
	}, this);

	btnSimPlay->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
					 wxCommandEventHandler(WinHotel::OnSimPlay), this);
	btnSimPausa->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
					 wxCommandEventHandler(WinHotel::OnSimPausa), this);
	m_choiceSimVelocidad->Bind(wxEVT_COMMAND_CHOICE_SELECTED,
							   wxCommandEventHandler(WinHotel::OnSimVelocidad), this);

	// Mantener el total del formulario de reservas actualizado mientras se edita.
	m_choiceResHabitacion->Bind(wxEVT_COMMAND_CHOICE_SELECTED,
		[this](wxCommandEvent& e) { ActualizarTotalReserva(); e.Skip(); });
	m_dateResCheckIn->Bind(wxEVT_DATE_CHANGED,
		[this](wxDateEvent& e) { ActualizarTotalReserva(); e.Skip(); });
	m_dateResCheckOut->Bind(wxEVT_DATE_CHANGED,
		[this](wxDateEvent& e) { ActualizarTotalReserva(); e.Skip(); });
	m_spinResCantidad->Bind(wxEVT_SPINCTRL,
		[this](wxSpinEvent& e) { ActualizarTotalReserva(); e.Skip(); });

	// Autocompletado de DNI con los huéspedes registrados.
	m_txtResDni->Bind(wxEVT_TEXT, &WinHotel::OnResDniTexto, this);

	// Iniciar simulador PAUSADO por defecto (usa hora real hasta que se presione Play)
	btnSimPlay->Enable(true);
	btnSimPausa->Enable(false);
	ActualizarRelojSimulado();

	AplicarPermisosDeSesion();
	Maximize();
}

WinHotel::~WinHotel() {
	if (m_timerSimulador != nullptr) {
		m_timerSimulador->Stop();
		// wxTimer con owner (this) lo destruye wxWindow; solo detener.
		m_timerSimulador = nullptr;
	}
}

void WinHotel::AplicarPermisosDeSesion() {
	if (!m_sesion.estaIniciada()) return;

	bool esAdmin = (m_sesion.getNivel() == NivelUsuario::Administrador);
	bool esRecepcionista = (m_sesion.getNivel() == NivelUsuario::Recepcionista);
	bool esMantenimiento = (m_sesion.getNivel() == NivelUsuario::Mantenimiento);

	if (esAdmin) {
		// Todo habilitado
		return;
	}

	if (esMantenimiento) {
		// Todo deshabilitado excepto ver listas
		m_gridHabitaciones->EnableEditing(false);
		m_gridReservas->EnableEditing(false);
		m_gridHuespedes->EnableEditing(false);

		// Deshabilitar todos los botones de acción
		btnHabAgregar->Enable(false);
		btnHabModificar->Enable(false);
		btnHabEliminar->Enable(false);
		btnHabLimpiar->Enable(false);

		m_txtHabNumero->Enable(false);
		m_txtHabPiso->Enable(false);
		m_txtHabCapacidad->Enable(false);
		m_txtHabPrecio->Enable(false);
		m_choiceHabTipo->Enable(false);
		m_chkHabDisponible->Enable(false);
		m_chkHabPremium->Enable(false);
		m_txtHabInteres->Enable(false);

		btnResCrear->Enable(false);
		btnResCalcular->Enable(false);
		btnResEliminar->Enable(false);
		btnResCheckIn->Enable(false);
		btnResCheckOut->Enable(false);
		btnResModificar->Enable(false);
		btnResPagar->Enable(false);

		m_choiceResHabitacion->Enable(false);
		m_txtResDni->Enable(false);
		m_spinResCantidad->Enable(false);
		m_dateResCheckIn->Enable(false);
		m_dateResCheckOut->Enable(false);

		btnHueAgregar->Enable(false);
		btnHueModificar->Enable(false);
		btnHueLimpiar->Enable(false);
		btnHueEliminar->Enable(false);

		m_txtHueDni->Enable(false);
		m_txtHueNombre->Enable(false);
		m_txtHueApellido->Enable(false);
		m_txtHueCorreo->Enable(false);

		btnEstCalcular->Enable(false);
		btnEstComprobante->Enable(false);
		btnEstExportarClientes->Enable(false);
		m_choiceEstTipo->Enable(false);

		btnResOpciones->Enable(false);
		btnSimPlay->Enable(false);
		btnSimPausa->Enable(false);
		m_choiceSimVelocidad->Enable(false);
		return;
	}

	// Recepcionista: puede gestionar reservas, huéspedes y ver estadísticas.
	// No puede tocar nada de habitaciones.
	m_gridHabitaciones->EnableEditing(false);

	btnHabAgregar->Enable(false);
	btnHabModificar->Enable(false);
	btnHabEliminar->Enable(false);
	btnHabLimpiar->Enable(false);
	btnHabBuscar->Enable(false);
	btnHabFiltrar->Enable(false);
	btnHabVerTodas->Enable(false);

	m_txtHabNumero->Enable(false);
	m_txtHabPiso->Enable(false);
	m_txtHabCapacidad->Enable(false);
	m_txtHabPrecio->Enable(false);
	m_choiceHabTipo->Enable(false);
	m_chkHabDisponible->Enable(false);
	m_chkHabPremium->Enable(false);
	m_txtHabInteres->Enable(false);
	m_txtHabBuscarNro->Enable(false);
	m_choiceHabFiltroTipo->Enable(false);
	m_dateHabFiltroDesde->Enable(false);
	m_dateHabFiltroHasta->Enable(false);
	btnHabFiltrarRango->Enable(false);

	// Reservas, Huéspedes y Estadísticas quedan habilitados para recepcionista
	btnResOpciones->Enable(true);
	btnSimPlay->Enable(true);
	btnSimPausa->Enable(false);
	m_choiceSimVelocidad->Enable(true);
}

// ==================== Implementación de DialogLogin ====================

WinHotel::DialogLogin::DialogLogin(wxWindow* parent, Sesion& sesion)
	: LoginDialog(parent), m_sesion(sesion), m_exitoso(false) {
	wxMemoryInputStream stream(splashJpegData, splashJpegData_len);
	wxImage img(stream, wxBITMAP_TYPE_JPEG);
	if (img.IsOk()) {
		img.Rescale(1074, 405, wxIMAGE_QUALITY_HIGH);
		m_bitmap2->SetBitmap(wxBitmap(img));
	}
	SetMinSize(wxSize(250, 250));
	Fit();
	Centre(wxBOTH);
}

void WinHotel::DialogLogin::OnIngresar(wxCommandEvent& event) {
	wxString usuario = m_txtUsuario->GetValue();
	wxString clave = m_txtClave->GetValue();

	if (usuario.IsEmpty() || clave.IsEmpty()) {
		wxMessageBox(wxT("Ingrese usuario y clave."), wxT("Error"), wxOK | wxICON_WARNING, this);
		return;
	}

	if (m_sesion.iniciarSesion(std::string(usuario.mb_str()), std::string(clave.mb_str()))) {
		m_exitoso = true;
		EndModal(wxID_OK);
	} else {
		wxMessageBox(wxT("Usuario o clave incorrectos."), wxT("Error"), wxOK | wxICON_ERROR, this);
	}
}

void WinHotel::DialogLogin::OnCancelar(wxCommandEvent& event) {
	m_exitoso = false;
	EndModal(wxID_CANCEL);
}

void WinHotel::ConfigurarGrids() {
	const char* habCols[] = {"Nro", "Piso", "Tipo", "Capacidad", "Precio", "Habilitada"};
	for (int i = 0; i < 6; ++i) m_gridHabitaciones->SetColLabelValue(i, habCols[i]);
	m_gridHabitaciones->EnableEditing(false);
	m_gridHabitaciones->SetSelectionMode(wxGrid::wxGridSelectRows);

	const char* hueCols[] = {"DNI", "Nombre", "Apellido", "Correo", "Reservas", "Estadías"};
	for (int i = 0; i < 6; ++i) {
		m_gridHuespedes->SetColLabelValue(i, wxString::FromUTF8(hueCols[i]));
	}
	m_gridHuespedes->EnableEditing(false);
	m_gridHuespedes->SetSelectionMode(wxGrid::wxGridSelectRows);

	const char* resCols[] = {"Hab", "DNI", "Cant", "Check-in", "Check-out", "Noches", "Total", "Estado"};
	for (int i = 0; i < 8; ++i) m_gridReservas->SetColLabelValue(i, resCols[i]);
	m_gridReservas->EnableEditing(false);
	m_gridReservas->SetSelectionMode(wxGrid::wxGridSelectRows);
}

void WinHotel::CargarDatosIniciales() {
	m_gestor.CargarDesdeArchivo();
	m_reservasNotificadasVencimiento.clear();
	m_reservasNoShowMantenidas.clear();
	m_estadiasNotificadasVencidas.clear();
	RefrescarTodo();

	LimpiarFormHabitacion();
	LimpiarFormReserva();
}

void WinHotel::RefrescarHabitaciones() {
	int filtro = m_choiceHabFiltroTipo->GetSelection();
	if (filtro < 0) filtro = 0;

	Fecha desde;
	Fecha hasta;
	bool rangoValido = m_filtroRangoActivo && RangoFiltroHabitaciones(desde, hasta);
	unsigned int huespedes = HuespedesFiltroHabitaciones();

	vector<Habitacion*> visibles;
	for (Habitacion* h : m_gestor.getHabitaciones()) {
		if (!CoincideFiltroTipo(h, filtro)) continue;
		if (rangoValido &&
		    !m_gestor.HabitacionDisponibleEnRango(h->getNumero(), desde, hasta, huespedes)) {
			continue;
		}
		visibles.push_back(h);
	}

	if (m_gridHabitaciones->GetNumberRows() > 0) {
		m_gridHabitaciones->DeleteRows(0, m_gridHabitaciones->GetNumberRows());
	}
	if (!visibles.empty()) {
		m_gridHabitaciones->AppendRows(static_cast<int>(visibles.size()));
	}

	for (int i = 0; i < static_cast<int>(visibles.size()); ++i) {
		Habitacion* h = visibles[i];
		m_gridHabitaciones->SetCellValue(i, 0, wxString::Format("%u", h->getNumero()));
		m_gridHabitaciones->SetCellValue(i, 1, wxString::Format("%u", h->getPiso()));
		m_gridHabitaciones->SetCellValue(i, 2, TipoHabitacionAString(h->Tipo()));
		m_gridHabitaciones->SetCellValue(i, 3, wxString::Format("%u", h->getCapacidad()));
		m_gridHabitaciones->SetCellValue(i, 4, wxString::Format("%.2f", h->getPrecio()));
		m_gridHabitaciones->SetCellValue(i, 5, "Si");
	}

	m_gridHabitaciones->AutoSizeColumns();
	m_gridHabitaciones->AdjustScrollbars();
	m_gridHabitaciones->ForceRefresh();
}

void WinHotel::RefrescarHuespedes() {
	if (m_gridHuespedes->GetNumberRows() > 0) {
		m_gridHuespedes->DeleteRows(0, m_gridHuespedes->GetNumberRows());
	}

	std::vector<GestorHotel::InfoHuespedGrid> info = m_gestor.ObtenerInfoHuespedesGrid();
	if (!info.empty()) {
		m_gridHuespedes->AppendRows(static_cast<int>(info.size()));
	}

	for (int i = 0; i < static_cast<int>(info.size()); ++i) {
		const GestorHotel::InfoHuespedGrid& h = info[i];
		m_gridHuespedes->SetCellValue(i, 0, wxString::Format("%u", h.dni));
		m_gridHuespedes->SetCellValue(i, 1, TextoFijo(h.nombre.c_str(), Huesped::LONGITUD_TEXTO));
		m_gridHuespedes->SetCellValue(i, 2, TextoFijo(h.apellido.c_str(), Huesped::LONGITUD_TEXTO));
		m_gridHuespedes->SetCellValue(i, 3, TextoFijo(h.correo.c_str(), Huesped::LONGITUD_TEXTO));
		m_gridHuespedes->SetCellValue(i, 4, wxString::Format("%u", h.cantReservas));
		m_gridHuespedes->SetCellValue(i, 5, wxString::Format("%u", h.cantEstadias));
	}

	m_gridHuespedes->AutoSizeColumns();
	m_gridHuespedes->AdjustScrollbars();
	m_gridHuespedes->ForceRefresh();
}

void WinHotel::RefrescarReservas() {
	wxString filtro = m_txtResBuscar->GetValue();
	filtro.Trim(true).Trim(false);

	const vector<Reserva>& reservas = m_gestor.getReservas();
	m_filasReservas.clear();

	for (size_t i = 0; i < reservas.size(); ++i) {
		const Reserva& r = reservas[i];
		if (!filtro.IsEmpty()) {
			wxString datos = wxString::Format("%u %u ", r.getNumeroHabitacion(), r.getDniResponsable());
			datos += FechaAString(r.getFechaInicio()) + " " + FechaAString(r.getFechaSalida());
			if (!datos.Lower().Contains(filtro.Lower())) continue;
		}
		m_filasReservas.push_back(i);
	}

	if (m_gridReservas->GetNumberRows() > 0) {
		m_gridReservas->DeleteRows(0, m_gridReservas->GetNumberRows());
	}
	if (!m_filasReservas.empty()) {
		m_gridReservas->AppendRows(static_cast<int>(m_filasReservas.size()));
	}

	FechaHora ahora = ObtenerHoraActualEfectiva();

	for (int fila = 0; fila < static_cast<int>(m_filasReservas.size()); ++fila) {
		const Reserva& r = reservas[m_filasReservas[fila]];
		std::string estado = EstadoReservaAString(r.Estado(ahora));
		const Estadia* estadia = m_gestor.BuscarEstadiaPorReserva(r.getIdReserva());
		if (estadia != nullptr) {
			if (estadia->getEstado() == EstadoEstadia::EnCurso) {
				estado = "Hospedado";
			} else if (estadia->getEstado() == EstadoEstadia::Finalizada) {
				estado = "Check-out";
			}
		}
		m_gridReservas->SetCellValue(fila, 0, wxString::Format("%u", r.getNumeroHabitacion()));
		m_gridReservas->SetCellValue(fila, 1, wxString::Format("%u", r.getDniResponsable()));
		m_gridReservas->SetCellValue(fila, 2, wxString::Format("%u", r.getCantidadHuespedes()));
		m_gridReservas->SetCellValue(fila, 3, FechaAString(r.getFechaInicio()));
		m_gridReservas->SetCellValue(fila, 4, FechaAString(r.getFechaSalida()));
		m_gridReservas->SetCellValue(fila, 5, wxString::Format("%u", r.CalcularNoches()));
		m_gridReservas->SetCellValue(fila, 6, wxString::Format("%.2f", r.CalcularTotal()));
		m_gridReservas->SetCellValue(fila, 7, wxString::FromUTF8(estado.c_str()));
	}

	m_gridReservas->AutoSizeColumns();
	m_gridReservas->AdjustScrollbars();
	m_gridReservas->ForceRefresh();

	// El refresco quita la selección: el formulario vuelve al modo creación.
	ActualizarModoEdicionReserva(false);
	m_spinResCantidad->SetRange(1, 20);
}

void WinHotel::RefrescarComboReservas() {
	// recordar la habitacion seleccionada para no perderla al refrescar
	unsigned int numeroSeleccionado = 0;
	bool habiaSeleccion = false;
	int seleccion = m_choiceResHabitacion->GetSelection();
	if (seleccion >= 0 && seleccion < static_cast<int>(m_comboHabitaciones.size())) {
		numeroSeleccionado = m_comboHabitaciones[seleccion];
		habiaSeleccion = true;
	}

	m_choiceResHabitacion->Clear();
	m_comboHabitaciones.clear();

	const vector<Habitacion*>& habitaciones = m_gestor.getHabitaciones();
	for (Habitacion* h : habitaciones) {
		wxString etiqueta = wxString::Format("%u - %s - Piso %u",
		                                     h->getNumero(),
		                                     TipoHabitacionAString(h->Tipo()).c_str(),
		                                     h->getPiso());
		if (!h->getDisponibilidad()) {
			etiqueta += " (fuera de servicio)";
		}
		m_choiceResHabitacion->Append(etiqueta);
		m_comboHabitaciones.push_back(h->getNumero());
	}

	int nuevaSeleccion = -1;
	if (habiaSeleccion) {
		for (size_t i = 0; i < m_comboHabitaciones.size(); ++i) {
			if (m_comboHabitaciones[i] == numeroSeleccionado) {
				nuevaSeleccion = static_cast<int>(i);
				break;
			}
		}
	}
	if (nuevaSeleccion == -1 && !m_comboHabitaciones.empty()) {
		nuevaSeleccion = 0;
	}
	if (!m_comboHabitaciones.empty()) {
		m_choiceResHabitacion->SetSelection(nuevaSeleccion);
	}
}

void WinHotel::RefrescarTodo() {
	RefrescarHabitaciones();
	RefrescarHuespedes();
	RefrescarReservas();
	RefrescarComboReservas();
	ActualizarEstadisticas();
	
	this->Layout(); // obliga a todos los sizers a recalcular proporciones y scrollbars	
}

void WinHotel::LimpiarFormHabitacion() {
	m_txtHabNumero->Clear();
	m_txtHabPiso->Clear();
	m_txtHabCapacidad->Clear();
	m_txtHabPrecio->Clear();
	m_choiceHabTipo->SetSelection(0);
	m_chkHabDisponible->SetValue(true);
	m_chkHabPremium->SetValue(false);
	m_txtHabInteres->SetValue("0");
	ActualizarHabilitacionSuite();
	m_gridHabitaciones->ClearSelection();
}

void WinHotel::LimpiarFormHuesped() {
	m_txtHueDni->Clear();
	m_txtHueNombre->Clear();
	m_txtHueApellido->Clear();
	m_txtHueCorreo->Clear();
	m_gridHuespedes->ClearSelection();
}

void WinHotel::LimpiarFormReserva() {
	ActualizarModoEdicionReserva(false);
	if (m_choiceResHabitacion->GetCount() > 0) m_choiceResHabitacion->SetSelection(0);
	m_txtResDni->ChangeValue(wxEmptyString);
	ActualizarOpcionesDni(wxEmptyString, false);
	m_spinResCantidad->SetRange(1, 20);
	m_spinResCantidad->SetValue(1);
	Fecha hoy = ObtenerHoraActualEfectiva().getFecha();
	FechaACtrl(hoy, m_dateResCheckIn);
	FechaACtrl(hoy.SumarDias(1), m_dateResCheckOut);
	m_lblResTotal->SetLabel("Total: $0.00");
	m_gridReservas->ClearSelection();
}

void WinHotel::ActualizarModoEdicionReserva(bool editando) {
	// Como en habitaciones, el formulario es el unico lugar para editar.
	// Al seleccionar una reserva solo se permiten cambiar salida y huespedes.
	m_choiceResHabitacion->Enable(!editando);
	m_txtResDni->Enable(!editando);
	m_dateResCheckIn->Enable(!editando);
	m_dateResCheckOut->Enable(true);
	m_spinResCantidad->Enable(true);
}

void WinHotel::ActualizarTotalReserva() {
	int fila = FilaSeleccionada(m_gridReservas);
	int cant = m_spinResCantidad->GetValue();
	int noches = 0;
	float total = 0.0f;
	bool valido = false;

	if (fila >= 0 && fila < static_cast<int>(m_filasReservas.size())) {
		// Editando una reserva: usar el precio congelado de esa reserva.
		const Reserva& r = m_gestor.getReservas()[m_filasReservas[fila]];
		noches = r.getFechaInicio().CalcularNochesHasta(FechaDeCtrl(m_dateResCheckOut));
		if (noches > 0 && cant > 0) {
			float precioNoche = r.getPrecioNoche();
			bool porPersona = r.getTarifaPorPersona();
			if (precioNoche <= 0.0f) {
				Habitacion* h = r.getHabitacion();
				if (h != nullptr) {
					precioNoche = h->getPrecio();
					porPersona = (h->Tipo() == TipoHabitacion::Compartida);
				}
			}
			if (precioNoche > 0.0f) {
				total = precioNoche * static_cast<float>(noches) *
				        (porPersona ? static_cast<float>(cant) : 1.0f);
				valido = true;
			}
		}
	} else {
		// Formulario de creacion: usar la tarifa actual de la habitacion.
		int seleccion = m_choiceResHabitacion->GetSelection();
		if (seleccion >= 0 && seleccion < static_cast<int>(m_comboHabitaciones.size())) {
			Habitacion* h = m_gestor.BuscarHabitacion(m_comboHabitaciones[seleccion]);
			if (h != nullptr) {
				Fecha checkIn = FechaDeCtrl(m_dateResCheckIn);
				Fecha checkOut = FechaDeCtrl(m_dateResCheckOut);
				noches = checkIn.CalcularNochesHasta(checkOut);
				if (noches > 0 && cant > 0 &&
				    static_cast<unsigned int>(cant) <= h->getCapacidad()) {
					total = h->CalcularTarifa(static_cast<unsigned int>(noches),
					                           static_cast<unsigned int>(cant));
					valido = true;
				}
			}
		}
	}

	if (valido) {
		m_lblResTotal->SetLabel(
		    wxString::Format("Total: $%.2f (%d noches)", total, noches));
	} else {
		m_lblResTotal->SetLabel("Total: --");
	}
}

Fecha WinHotel::FechaDeCtrl(wxDatePickerCtrl* c) const {
	wxDateTime d = c->GetValue();
	return Fecha(d.GetDay(), d.GetMonth() + 1, d.GetYear());
}

void WinHotel::FechaACtrl(const Fecha& f, wxDatePickerCtrl* c) {
	c->SetValue(wxDateTime(f.getDia(), static_cast<wxDateTime::Month>(f.getMes() - 1), f.getAnio()));
}

wxString WinHotel::FechaAString(const Fecha& f) const {
	return wxString::Format("%02u/%02u/%04u", f.getDia(), f.getMes(), f.getAnio());
}

void WinHotel::InicializarFiltroFechas() {
	Fecha hoy = ObtenerHoraActualEfectiva().getFecha();
	FechaACtrl(hoy, m_dateHabFiltroDesde);
	FechaACtrl(hoy.SumarDias(1), m_dateHabFiltroHasta);
}

bool WinHotel::RangoFiltroHabitaciones(Fecha& desde, Fecha& hasta) const {
	desde = FechaDeCtrl(m_dateHabFiltroDesde);
	hasta = FechaDeCtrl(m_dateHabFiltroHasta);
	return desde.esValida() && hasta.esValida() && desde < hasta;
}

unsigned int WinHotel::HuespedesFiltroHabitaciones() const {
	return 1;
}

void WinHotel::ActualizarHabilitacionSuite() {
	bool esSuite = (m_choiceHabTipo->GetSelection() == 1);
	m_chkHabPremium->Enable(esSuite);
	m_txtHabInteres->Enable(esSuite);
}

void WinHotel::ActualizarEstadisticas() {
	int filtro = m_choiceEstTipo->GetSelection();
	if (filtro < 0) filtro = 0;

	Fecha hoy = ObtenerHoraActualEfectiva().getFecha();
	ResumenEstadisticas resumen = m_gestor.CalcularResumen(FiltroDesdeCombo(filtro), hoy);
	m_lblEstTotalHab->SetLabel(wxString::Format("%u", resumen.getTotal()));
	m_lblEstDisponibles->SetLabel(wxString::Format("%u", resumen.getDisponibles()));
	m_lblEstReservas->SetLabel(wxString::Format("%u", resumen.getReservas()));
	m_lblEstIngresos->SetLabel(wxString::Format("$%.2f", resumen.getIngresos()));
	m_lblEstEstadias->SetLabel(wxString::Format("%u", resumen.getEstadiasActivas()));
	m_lblEstHospedados->SetLabel(wxString::Format("%u", resumen.getHuespedesHospedados()));
	m_lblEstCobrados->SetLabel(wxString::Format("$%.2f", resumen.getIngresosCobrados()));
	m_lblEstPendiente->SetLabel(wxString::Format("$%.2f", resumen.getSaldoPendiente()));
	Layout();
}

bool WinHotel::HuespedDesdeFormulario(Huesped& datos, wxString& error) const {
	unsigned int dni = 0;
	if (!LeerUInt(m_txtHueDni, dni)) {
		error = wxString::FromUTF8("El DNI debe ser un número válido.");
		return false;
	}

	wxString nombre = m_txtHueNombre->GetValue();
	nombre.Trim(true).Trim(false);
	wxString apellido = m_txtHueApellido->GetValue();
	apellido.Trim(true).Trim(false);
	wxString correo = m_txtHueCorreo->GetValue();
	correo.Trim(true).Trim(false);

	datos = Huesped();
	datos.setDni(dni);
	if (!AsignarTextoHuesped(datos, &Huesped::setNombre, nombre, "Nombre", error)) return false;
	if (!AsignarTextoHuesped(datos, &Huesped::setApellido, apellido, "Apellido", error)) return false;
	if (!AsignarTextoHuesped(datos, &Huesped::setCorreoElectronico, correo, "Correo", error)) return false;

	return true;
}

void WinHotel::OnGuardar(wxCommandEvent& event) {
	m_gestor.GuardarEnArchivo();
	wxMessageBox("Datos guardados.");
}

void WinHotel::OnCargar(wxCommandEvent& event) {
	int respuesta = wxMessageBox(
								 wxString::FromUTF8("Se reemplazan los datos en memoria por los de los archivos .dat.\n¿Continuar?"),
		"Cargar", wxYES_NO | wxICON_QUESTION, this);

	if (respuesta != wxYES) return;

	m_gestor.CargarDesdeArchivo();
	m_reservasNotificadasVencimiento.clear();
	m_reservasNoShowMantenidas.clear();
	m_estadiasNotificadasVencidas.clear();
	RefrescarTodo();

	wxMessageBox("Datos cargados.", "Cargar", wxOK | wxICON_INFORMATION, this);
}

void WinHotel::OnSalir(wxCommandEvent& event) {
	int respuesta = wxMessageBox(
		"¿Guardar los datos antes de salir?",
		"Salir", wxYES_NO | wxCANCEL | wxICON_QUESTION, this);

	if (respuesta == wxCANCEL) return;
	if (respuesta == wxYES) m_gestor.GuardarEnArchivo();

	Close(true);
}

void WinHotel::OnSeleccionHabitacion(wxGridEvent& event) {
	int fila = event.GetRow();
	if (fila < 0) {
		event.Skip();
		return;
	}

	unsigned int numero = 0;
	if (!LeerNumeroDeFila(m_gridHabitaciones, fila, numero)) {
		event.Skip();
		return;
	}

	m_txtHabNumero->SetValue(m_gridHabitaciones->GetCellValue(fila, 0));
	m_txtHabPiso->SetValue(m_gridHabitaciones->GetCellValue(fila, 1));
	m_txtHabCapacidad->SetValue(m_gridHabitaciones->GetCellValue(fila, 3));
	m_txtHabPrecio->SetValue(m_gridHabitaciones->GetCellValue(fila, 4));
	m_chkHabDisponible->SetValue(m_gridHabitaciones->GetCellValue(fila, 5) == "Si");

	wxString tipo = m_gridHabitaciones->GetCellValue(fila, 2);
	int tipoIdx = 0;
	if (tipo == "Suite") tipoIdx = 1;
	else if (tipo == "Compartida") tipoIdx = 2;
	m_choiceHabTipo->SetSelection(tipoIdx);

	Habitacion* h = m_gestor.BuscarHabitacion(numero);
	HabitacionSuite* suite = dynamic_cast<HabitacionSuite*>(h);
	if (suite != nullptr) {
		m_chkHabPremium->SetValue(suite->getServicioPremium());
		m_txtHabInteres->SetValue(wxString::Format("%.2f", suite->getInteresServicio()));
	} else {
		m_chkHabPremium->SetValue(false);
		m_txtHabInteres->SetValue("0");
	}
	ActualizarHabilitacionSuite();

	event.Skip();
}

void WinHotel::OnTipoHabitacionChanged(wxCommandEvent& event) {
	ActualizarHabilitacionSuite();
	if (m_choiceHabTipo->GetSelection() != 1) {
		m_chkHabPremium->SetValue(false);
		m_txtHabInteres->SetValue("0");
	}
	event.Skip();
}

void WinHotel::OnAgregarHabitacion(wxCommandEvent& event) {
	unsigned int numero = 0;
	if (!LeerUInt(m_txtHabNumero, numero)) {
		wxMessageBox(wxString::FromUTF8("El número de habitación debe ser un número válido."),
					 wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		return;
	}

	Habitacion* nueva = nullptr;
	wxString error;
	if (!ConstruirHabitacion(numero, m_txtHabPiso, m_txtHabCapacidad, m_txtHabPrecio,
	                         m_choiceHabTipo, m_chkHabDisponible, m_chkHabPremium,
	                         m_txtHabInteres, nueva, error)) {
		wxMessageBox(error, "Datos inválidos", wxOK | wxICON_WARNING, this);
		return;
	}

	ResultadoOperacion resultado = m_gestor.AgregarHabitacion(nueva);
	
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarTodo();
		LimpiarFormHabitacion();
	
		wxMessageBox(
				 wxString::FromUTF8("Habitación agregada."),
				 "Habitaciones",
				 wxOK | wxICON_INFORMATION,
				 this
				 );
	break;
	
	case ResultadoOperacion::YaExiste:
		delete nueva;
	
		wxMessageBox(
				 wxString::FromUTF8("Ya existe una habitación con ese número."),
				 "Datos inválidos",
				 wxOK | wxICON_WARNING,
				 this
				 );
	break;
	
	case ResultadoOperacion::DatosInvalidos:
		delete nueva;
	
		wxMessageBox(
				 wxString::FromUTF8("Los datos de la habitación no son válidos."),
				 "Datos inválidos",
				 wxOK | wxICON_WARNING,
				 this
				 );
	break;
	
	default:
		delete nueva;
		break;
	}
}
	
void WinHotel::OnModificarHabitacion(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridHabitaciones);
	unsigned int numero = 0;
	if (fila < 0 || !LeerNumeroDeFila(m_gridHabitaciones, fila, numero)) {
		wxMessageBox(wxString::FromUTF8("Seleccione una habitación de la tabla."),
		             "Modificar", wxOK | wxICON_WARNING, this);
		return;
	}

	unsigned int numeroForm = 0;
	if (!LeerUInt(m_txtHabNumero, numeroForm)) {
		wxMessageBox(wxString::FromUTF8("El número de habitación es inválido."),
					 wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		return;
	}
	if (numeroForm != numero) {
		wxMessageBox(wxString::FromUTF8("El número de habitación no se puede cambiar."),
		             "Modificar", wxOK | wxICON_WARNING, this);
		return;
	}

	Habitacion* nueva = nullptr;
	wxString error;
	if (!ConstruirHabitacion(numero, m_txtHabPiso, m_txtHabCapacidad, m_txtHabPrecio,
	                         m_choiceHabTipo, m_chkHabDisponible, m_chkHabPremium,
	                         m_txtHabInteres, nueva, error)) {
		wxMessageBox(error, wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		return;
	}

	ResultadoOperacion resultado = m_gestor.ModificarHabitacion(numero, nueva);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarTodo();
		LimpiarFormHabitacion();
		wxMessageBox(wxString::FromUTF8("Habitación modificada."), "Habitaciones", wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::DatosInvalidos:
		delete nueva;
		wxMessageBox(wxString::FromUTF8("Los datos de la habitación no son válidos o no se puede reducir la capacidad por debajo de reservas existentes."),
		             "Modificar", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		delete nueva;
		wxMessageBox(wxString::FromUTF8("No se encontró la habitación a modificar."),
		             "Modificar", wxOK | wxICON_WARNING, this);
		break;
	default:
		delete nueva;
		break;
	}
}

void WinHotel::OnEliminarHabitacion(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridHabitaciones);
	unsigned int numero = 0;
	if (fila < 0 || !LeerNumeroDeFila(m_gridHabitaciones, fila, numero)) {
		wxMessageBox(wxString::FromUTF8("Seleccione una habitación de la tabla."),
		             "Eliminar", wxOK | wxICON_WARNING, this);
		return;
	}

	ResultadoOperacion resultado = m_gestor.EliminarHabitacion(numero);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarTodo();
		LimpiarFormHabitacion();
		wxMessageBox(wxString::FromUTF8("Habitación eliminada."), "Habitaciones", wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::TieneReservas:
		wxMessageBox(wxString::FromUTF8("No se puede eliminar: la habitación tiene reservas asociadas."),
		             "Eliminar", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox(wxString::FromUTF8("No se encontró la habitación a eliminar."),
		             "Eliminar", wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox(wxString::FromUTF8("No se pudo eliminar la habitación."), "Error", wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnLimpiarHabitacion(wxCommandEvent& event) {
	LimpiarFormHabitacion();
}

void WinHotel::OnBuscarHabitacion(wxCommandEvent& event) {
	unsigned int numero = 0;
	if (!LeerUInt(m_txtHabBuscarNro, numero)) {
		wxMessageBox(wxString::FromUTF8("Ingrese un número de habitación válido."),
		             "Buscar", wxOK | wxICON_WARNING, this);
		return;
	}

	if (m_gestor.BuscarHabitacion(numero) == nullptr) {
		wxMessageBox(wxString::FromUTF8("No existe una habitación con ese número."),
		             "Buscar", wxOK | wxICON_INFORMATION, this);
		return;
	}

	RefrescarHabitaciones();

	auto buscarFila = [&]() -> int {
		wxString texto = wxString::Format("%u", numero);
		for (int fila = 0; fila < m_gridHabitaciones->GetNumberRows(); ++fila) {
			if (m_gridHabitaciones->GetCellValue(fila, 0) == texto) return fila;
		}
		return -1;
	};

	int fila = buscarFila();
	if (fila < 0) {
		// La habitacion existe pero el filtro la oculta: mostramos todas.
		m_choiceHabFiltroTipo->SetSelection(0);
		m_filtroRangoActivo = false;
		RefrescarHabitaciones();
		fila = buscarFila();
	}

	if (fila < 0) {
		wxMessageBox(wxString::FromUTF8("No se pudo ubicar la habitación en la tabla."),
		             "Buscar", wxOK | wxICON_WARNING, this);
		return;
	}

	m_gridHabitaciones->ClearSelection();
	m_gridHabitaciones->SelectRow(fila);
	m_gridHabitaciones->SetGridCursor(fila, 0);
	m_gridHabitaciones->MakeCellVisible(fila, 0);
}

void WinHotel::OnFiltrarHabitaciones(wxCommandEvent& event) {
	bool porRango = (event.GetEventObject() == btnHabFiltrarRango);

	if (porRango) {
		Fecha desde;
		Fecha hasta;
		if (!RangoFiltroHabitaciones(desde, hasta)) {
			wxMessageBox(wxString::FromUTF8("La fecha de salida debe ser posterior a la fecha de entrada."),
			             "Filtrar", wxOK | wxICON_WARNING, this);
			return;
		}
	}

	m_filtroRangoActivo = porRango;
	RefrescarHabitaciones();
}

void WinHotel::OnVerTodasHabitaciones(wxCommandEvent& event) {
	m_choiceHabFiltroTipo->SetSelection(0);
	m_filtroRangoActivo = false;

	Fecha hoy = ObtenerHoraActualEfectiva().getFecha();
	FechaACtrl(hoy, m_dateHabFiltroDesde);
	FechaACtrl(hoy.SumarDias(1), m_dateHabFiltroHasta);

	RefrescarHabitaciones();
}

void WinHotel::OnSeleccionReserva(wxGridEvent& event) {
	int fila = event.GetRow();
	if (fila < 0 || fila >= static_cast<int>(m_filasReservas.size())) {
		event.Skip();
		return;
	}

	m_gridReservas->SelectRow(fila);
	m_gridReservas->SetGridCursor(fila, 0);

	const Reserva& r = m_gestor.getReservas()[m_filasReservas[fila]];

	for (size_t i = 0; i < m_comboHabitaciones.size(); ++i) {
		if (m_comboHabitaciones[i] == r.getNumeroHabitacion()) {
			m_choiceResHabitacion->SetSelection(static_cast<int>(i));
			break;
		}
	}
	wxString dniTexto = wxString::Format("%u", r.getDniResponsable());
	m_txtResDni->ChangeValue(dniTexto);
	ActualizarOpcionesDni(dniTexto, false);
	Habitacion* h = m_gestor.BuscarHabitacion(r.getNumeroHabitacion());
	int maxCantidad = (h != nullptr) ? static_cast<int>(h->getCapacidad()) : 20;
	if (maxCantidad < 1) maxCantidad = 1;
	m_spinResCantidad->SetRange(1, maxCantidad);
	m_spinResCantidad->SetValue(static_cast<int>(r.getCantidadHuespedes()));
	FechaACtrl(r.getFechaInicio(), m_dateResCheckIn);
	FechaACtrl(r.getFechaSalida(), m_dateResCheckOut);
	ActualizarModoEdicionReserva(true);
	ActualizarTotalReserva();

	event.Skip();
}

void WinHotel::ActualizarOpcionesDni(const wxString& textoOriginal, bool abrir) {
	wxString texto = textoOriginal;
	texto.Trim(true).Trim(false);

	wxArrayString opciones;
	if (!texto.IsEmpty()) {
		std::set<unsigned int> coincidencias;
		for (const Huesped& h : m_gestor.getHuespedes()) {
			wxString dni = wxString::Format("%u", h.getDni());
			if (dni.StartsWith(texto)) {
				coincidencias.insert(h.getDni());
			}
		}

		// Limitar la lista para que el desplegable siga siendo util.
		int agregadas = 0;
		for (unsigned int dni : coincidencias) {
			if (agregadas >= 20) break;
			opciones.Add(wxString::Format("%u", dni));
			++agregadas;
		}
	}

	long posicion = m_txtResDni->GetInsertionPoint();
	m_actualizandoDni = true;
	m_txtResDni->Set(opciones);
	m_txtResDni->ChangeValue(textoOriginal);
	m_txtResDni->SetInsertionPoint(posicion);
	m_actualizandoDni = false;

	bool coincidenciaExacta = false;
	for (size_t i = 0; i < opciones.GetCount(); ++i) {
		if (opciones[i] == texto) {
			coincidenciaExacta = true;
			break;
		}
	}

	// Abrir sugerencias sin interrumpir la escritura: en wxGTK Popup() puede
	// mover el foco al desplegable, así que devolvemos foco y caret al combo.
	if (abrir && !coincidenciaExacta && opciones.GetCount() > 0 &&
	    FindFocus() == m_txtResDni) {
		m_txtResDni->Popup();
		m_txtResDni->SetFocus();
		m_txtResDni->ChangeValue(textoOriginal);
		m_txtResDni->SetInsertionPoint(posicion);
	}
}

void WinHotel::OnResDniTexto(wxCommandEvent& event) {
	if (m_actualizandoDni) {
		event.Skip();
		return;
	}

	ActualizarOpcionesDni(m_txtResDni->GetValue(), true);
	event.Skip();
}

void WinHotel::OnCrearReserva(wxCommandEvent& event) {
	int seleccion = m_choiceResHabitacion->GetSelection();
	if (seleccion < 0 || seleccion >= static_cast<int>(m_comboHabitaciones.size())) {
		wxMessageBox(wxString::FromUTF8("Seleccione una habitación."),
		             "Nueva reserva", wxOK | wxICON_WARNING, this);
		return;
	}
	
	unsigned int numero = m_comboHabitaciones[seleccion];

	wxString dniTexto = m_txtResDni->GetValue();
	dniTexto.Trim(true).Trim(false);
	
	if (dniTexto.IsEmpty()) {
		wxMessageBox(wxString::FromUTF8("Ingrese un DNI válido."),
					 "Nueva reserva", wxOK | wxICON_WARNING, this);
		return;
	}

	unsigned long dniLong = 0;
	if (!dniTexto.ToULong(&dniLong)) {
		wxMessageBox(wxString::FromUTF8("El DNI debe ser un número válido."),
					 "Nueva reserva", wxOK | wxICON_WARNING, this);
		return;
	}
	unsigned int dni = static_cast<unsigned int>(dniLong);

	int cant = m_spinResCantidad->GetValue();

	Fecha checkIn = FechaDeCtrl(m_dateResCheckIn);
	Fecha checkOut = FechaDeCtrl(m_dateResCheckOut);

	// Usar la hora efectiva (simulada si está en play, real si está en pausa)
	FechaHora ahoraEfectiva = ObtenerHoraActualEfectiva();

	ResultadoOperacion resultado = m_gestor.CrearReserva(
		numero, dni, static_cast<unsigned int>(cant), checkIn, checkOut, ahoraEfectiva);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarTodo();
		wxMessageBox(wxString::Format("Reserva creada. Total: $%.2f", m_gestor.getReservas().back().CalcularTotal()),
		             "Nueva reserva", wxOK | wxICON_INFORMATION, this);
		LimpiarFormReserva();
		break;
	case ResultadoOperacion::DatosInvalidos:
		wxMessageBox(wxString::FromUTF8("Los datos de la reserva no son válidos (cantidad, fechas o disponibilidad)."),
		             "Nueva reserva", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox(wxString::FromUTF8("No existe el huésped o la habitación especificada."),
		             "Nueva reserva", wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox(wxString::FromUTF8("No se pudo crear la reserva."), "Error", wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnCalcularTotalReserva(wxCommandEvent& event) {
	ActualizarTotalReserva();
}

void WinHotel::OnEliminarReserva(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridReservas);
	if (fila < 0 || fila >= static_cast<int>(m_filasReservas.size())) {
		wxMessageBox("Seleccione una reserva de la tabla.",
		             "Eliminar reserva", wxOK | wxICON_WARNING, this);
		return;
	}

	size_t indice = m_filasReservas[fila];
	const Reserva& r = m_gestor.getReservas()[indice];
	unsigned int idReserva = r.getIdReserva();

	int respuesta = wxMessageBox(
		wxString::Format(wxString::FromUTF8("¿Eliminar la reserva de la habitación %u para el DNI %u?"),
		                 r.getNumeroHabitacion(), r.getDniResponsable()),
		"Eliminar reserva", wxYES_NO | wxICON_QUESTION, this);
	if (respuesta != wxYES) return;

	ResultadoOperacion resultado = m_gestor.EliminarReserva(indice);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		m_reservasNotificadasVencimiento.erase(idReserva);
		m_reservasNoShowMantenidas.erase(idReserva);
		m_estadiasNotificadasVencidas.erase(idReserva);
		RefrescarTodo();
		LimpiarFormReserva();
		wxMessageBox("Reserva eliminada.", "Reservas", wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::TieneDatosAsociados:
		wxMessageBox("No se puede eliminar: la reserva tiene check-in, estadia o pagos asociados.",
		             "Eliminar reserva", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox("No se pudo eliminar la reserva.",
		             "Eliminar reserva", wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox("No se pudo eliminar la reserva.", "Error", wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnModificarReserva(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridReservas);
	if (fila < 0 || fila >= static_cast<int>(m_filasReservas.size())) {
		wxMessageBox("Seleccione una reserva de la tabla.",
		             "Modificar reserva", wxOK | wxICON_WARNING, this);
		return;
	}

	size_t indice = m_filasReservas[fila];
	const Reserva& r = m_gestor.getReservas()[indice];

	// El formulario ya está cargado con los datos de la reserva. Solo se
	// permiten cambiar salida y cantidad de huéspedes, igual que en habitaciones.
	int seleccion = m_choiceResHabitacion->GetSelection();
	if (seleccion < 0 || seleccion >= static_cast<int>(m_comboHabitaciones.size()) ||
	    m_comboHabitaciones[seleccion] != r.getNumeroHabitacion()) {
		wxMessageBox(wxString::FromUTF8("La habitación no se puede cambiar desde Modificar.\n"
		             "Cree una reserva nueva si necesita otra habitación."),
		             "Modificar reserva", wxOK | wxICON_WARNING, this);
		return;
	}

	unsigned int dniForm = 0;
	if (!LeerUInt(m_txtResDni, dniForm) || dniForm != r.getDniResponsable()) {
		wxMessageBox("El DNI del responsable no se puede cambiar desde Modificar.",
		             "Modificar reserva", wxOK | wxICON_WARNING, this);
		return;
	}

	Fecha entradaForm = FechaDeCtrl(m_dateResCheckIn);
	if (entradaForm != r.getFechaInicio()) {
		wxMessageBox("La fecha de entrada no se puede cambiar desde Modificar.",
		             "Modificar reserva", wxOK | wxICON_WARNING, this);
		return;
	}

	Fecha nuevaSalida = FechaDeCtrl(m_dateResCheckOut);
	int cant = m_spinResCantidad->GetValue();
	if (cant <= 0) {
		wxMessageBox(wxString::FromUTF8("La cantidad de huéspedes debe ser mayor a cero."),
		             "Modificar reserva", wxOK | wxICON_WARNING, this);
		return;
	}

	if (nuevaSalida == r.getFechaSalida() &&
	    static_cast<unsigned int>(cant) == r.getCantidadHuespedes()) {
		wxMessageBox("No se modificó la reserva.", "Modificar reserva",
		             wxOK | wxICON_INFORMATION, this);
		return;
	}

	ResultadoOperacion resultado =
		m_gestor.ModificarReserva(indice, nuevaSalida, static_cast<unsigned int>(cant));

	switch (resultado) {
	case ResultadoOperacion::Correcto: {
		float total = m_gestor.getReservas()[indice].CalcularTotal();
		RefrescarTodo();
		LimpiarFormReserva();
		wxMessageBox(wxString::Format("Reserva modificada. Nuevo total: $%.2f", total),
		             "Modificar reserva", wxOK | wxICON_INFORMATION, this);
		break;
	}
	case ResultadoOperacion::DatosInvalidos:
		wxMessageBox(wxString::FromUTF8("No se pudo modificar la reserva. Verifique la cantidad de "
		             "huéspedes y la disponibilidad para las nuevas fechas."),
		             "Modificar reserva", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox(wxString::FromUTF8("No se encontró la reserva o la habitación."), "Modificar reserva",
		             wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox("No se pudo modificar la reserva.", "Modificar reserva",
		             wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnRegistrarPago(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridReservas);
	if (fila < 0 || fila >= static_cast<int>(m_filasReservas.size())) {
		wxMessageBox("Seleccione una reserva de la tabla.",
		             "Pagar", wxOK | wxICON_WARNING, this);
		return;
	}

	size_t indice = m_filasReservas[fila];
	const Reserva& r = m_gestor.getReservas()[indice];
	unsigned int idReserva = r.getIdReserva();
	float pagado = m_gestor.TotalPagadoReserva(idReserva);
	FechaHora ahora = ObtenerHoraActualEfectiva();

	DialogPago dlg(this, r, pagado, m_gestor, ahora);
	if (dlg.ShowModal() != wxID_OK || !dlg.confirmado()) return;

	ResultadoOperacion resultado = m_gestor.RegistrarPago(
		idReserva, dlg.monto(), dlg.metodo(), ahora,
		m_sesion.getUsuarioActual(), "Pago registrado desde la interfaz");

	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarTodo();
		wxMessageBox(wxString::Format(
		                 "Pago registrado. Total pagado: $%.2f. Saldo pendiente: $%.2f.",
		                 m_gestor.TotalPagadoReserva(idReserva),
		                 m_gestor.SaldoPendienteReserva(idReserva, ahora)),
		             "Pagar", wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::DatosInvalidos:
		wxMessageBox("El monto no es valido. No puede superar el saldo pendiente "
		             "(incluye cargos por noches extra) ni el total pagado "
		             "(para una devolucion).",
		             "Pagar", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox("No se encontro la reserva.",
		             "Pagar", wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox("No se pudo registrar el pago.",
		             "Pagar", wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnCheckInReserva(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridReservas);
	if (fila < 0 || fila >= static_cast<int>(m_filasReservas.size())) {
		wxMessageBox("Seleccione una reserva de la tabla.",
		             "Check In", wxOK | wxICON_WARNING, this);
		return;
	}

	size_t indice = m_filasReservas[fila];
	const Reserva& r = m_gestor.getReservas()[indice];
	FechaHora ahora = ObtenerHoraActualEfectiva();

	if (m_gestor.BuscarEstadiaPorReserva(r.getIdReserva()) != nullptr) {
		wxMessageBox("Ya hay un check-in registrado para esta reserva.",
		             "Check In", wxOK | wxICON_WARNING, this);
		return;
	}

	EstadoReserva estado = r.Estado(ahora);

	if (estado == EstadoReserva::Futura) {
		wxString mensaje = "La reserva todavia no comenzo. El check-in se puede hacer a partir del ";
		mensaje += FechaAString(r.getFechaInicio());
		mensaje += ".";
		wxMessageBox(mensaje, "Check In", wxOK | wxICON_WARNING, this);
		return;
	}

	if (estado == EstadoReserva::Finalizada) {
		wxMessageBox("La reserva ya finalizo.", "Check In", wxOK | wxICON_WARNING, this);
		return;
	}

	// Si está Tardía, permitir check-in pero avisar
	if (estado == EstadoReserva::Tardia) {
		if (wxMessageBox(
		        wxString::FromUTF8(
		            "La reserva está TARDÍA (pasadas las 12:00 del día de check-in).\n"
		            "¿Desea continuar con el check-in?"),
		        wxString::FromUTF8("Check In Tardío"),
		        wxYES_NO | wxICON_WARNING, this) != wxYES) {
			return;
		}
	}

	DialogCheckIn dlg(this, r, m_gestor);
	if (dlg.ShowModal() != wxID_OK || !dlg.confirmado()) return;

	ResultadoOperacion resultado = m_gestor.RegistrarCheckIn(
		r.getIdReserva(), ahora, dlg.huespedes(), m_sesion.getUsuarioActual());

	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarTodo();
		wxMessageBox(wxString::Format(
		                 "Check-in registrado para la habitacion %u. La estadia finaliza el %s.",
		                 r.getNumeroHabitacion(),
		                 FechaAString(r.getFechaSalida()).c_str()),
		             "Check In", wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::YaExiste:
		wxMessageBox("Ya hay un check-in registrado para esta reserva.",
		             "Check In", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox("No se encontro la reserva o la habitacion.",
		             "Check In", wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox("No se pudo registrar el check-in.",
		             "Check In", wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnCheckOutReserva(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridReservas);
	if (fila < 0 || fila >= static_cast<int>(m_filasReservas.size())) {
		wxMessageBox("Seleccione una reserva de la tabla.",
		             "Check Out", wxOK | wxICON_WARNING, this);
		return;
	}

	CheckOutReserva(m_filasReservas[fila]);
}

void WinHotel::CheckOutReserva(size_t indice) {
	if (indice >= m_gestor.getReservas().size()) return;

	const Reserva& r = m_gestor.getReservas()[indice];
	Fecha hoy = ObtenerHoraActualEfectiva().getFecha();
	Fecha inicio = r.getFechaInicio();
	Fecha salida = r.getFechaSalida();
	unsigned int numero = r.getNumeroHabitacion();

	if (hoy < inicio) {
		wxString mensaje = "La reserva todavia no comenzo. El check-out estara disponible a partir del ";
		mensaje += FechaAString(inicio);
		mensaje += ".";
		wxMessageBox(mensaje, "Check Out", wxOK | wxICON_WARNING, this);
		return;
	}

	if (hoy == inicio) {
		wxMessageBox(wxString::Format(
			"No se puede hacer check-out el mismo dia de entrada.\n"
			"La estadia debe tener al menos una noche.\n\n"
			"Fecha actual (simulada): %s\n"
			"Fecha de entrada: %s\n"
			"Fecha de salida: %s\n\n"
			"Si necesita corregir la fecha de salida use el boton Modificar.",
			FechaAString(hoy).c_str(), FechaAString(inicio).c_str(),
			FechaAString(salida).c_str()),
			"Check Out", wxOK | wxICON_WARNING, this);
		return;
	}

	unsigned int idReserva = r.getIdReserva();
	const Estadia* estadia = m_gestor.BuscarEstadiaPorReserva(idReserva);
	if (estadia != nullptr && estadia->getEstado() == EstadoEstadia::Finalizada) {
		wxMessageBox("El check-out de esta reserva ya fue registrado.",
		             "Check Out", wxOK | wxICON_INFORMATION, this);
		return;
	}

	bool sinCheckIn = (estadia == nullptr);

	if (hoy > salida) {
		if (sinCheckIn || estadia->getEstado() != EstadoEstadia::EnCurso) {
			wxString mensaje = "La reserva ya finalizo segun la fecha de salida (";
			mensaje += FechaAString(salida);
			mensaje += "). No es necesario registrar el check-out.";
			wxMessageBox(mensaje, "Check Out", wxOK | wxICON_INFORMATION, this);
			return;
		}

		wxString mensaje = wxString::Format(
			"La estadia supero la fecha de salida (%s).\n\n"
			"Registrar el check-out hoy %s? La habitacion quedara libre.",
			FechaAString(salida).c_str(), FechaAString(hoy).c_str());
		if (wxMessageBox(mensaje, "Check Out", wxYES_NO | wxICON_WARNING, this) != wxYES) {
			return;
		}
	}

	if (hoy < salida) {
		wxString mensaje;
		if (sinCheckIn) {
			mensaje = "No hay check-in registrado. Se usaran los datos de la reserva.\n\n";
		}
		mensaje += wxString::Format(
			"Registrar el check-out de la habitacion %u (DNI %u) hoy %s?\n"
			"La reserva finalizara hoy y la habitacion quedara libre.",
			numero, r.getDniResponsable(), FechaAString(hoy).c_str());
		if (wxMessageBox(mensaje, "Check Out", wxYES_NO | wxICON_QUESTION, this) != wxYES) {
			return;
		}

		ResultadoOperacion acortar = m_gestor.ModificarReservaSalida(indice, hoy);
		if (acortar != ResultadoOperacion::Correcto) {
			wxMessageBox("No se pudo actualizar la fecha de salida de la reserva.",
			             "Check Out", wxOK | wxICON_ERROR, this);
			return;
		}
	} else if (sinCheckIn) {
		if (wxMessageBox("No hay check-in registrado. Se usaran los datos de la reserva para registrar el check-out.\n\nContinuar?",
		                 "Check Out", wxYES_NO | wxICON_WARNING, this) != wxYES) {
			return;
		}
	}

	// Delegar validación de saldo y registro de check-out a GestorHotel.
	ResultadoOperacion resultado = m_gestor.RealizarCheckOut(
		indice, hoy, m_sesion.getUsuarioActual(), hoy > salida);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarTodo();
		wxMessageBox(wxString::Format(
		                 "Check-out registrado. La habitacion %u queda libre.", numero),
		             "Check Out", wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::YaExiste:
		wxMessageBox("El check-out de esta reserva ya fue registrado.",
		             "Check Out", wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox("No se encontro la reserva o la habitacion.",
		             "Check Out", wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::DatosInvalidos:
		if (hoy < inicio || hoy == inicio) {
			wxMessageBox(wxString::Format(
				"La reserva no puede hacerse check-out en la fecha indicada. "
				"Fecha de entrada: %s, fecha de salida: %s, fecha actual: %s.",
				FechaAString(inicio).c_str(),
				FechaAString(salida).c_str(),
				FechaAString(hoy).c_str()),
				"Check Out", wxOK | wxICON_WARNING, this);
		} else {
			float saldo = m_gestor.SaldoPendienteReserva(idReserva);
			if (saldo > 0.005f) {
				wxMessageBox(wxString::Format(
					"No se puede hacer check-out: saldo pendiente de $%.2f. "
					"Registre un pago primero.", saldo),
					"Check Out", wxOK | wxICON_ERROR, this);
			} else {
				wxMessageBox("No se pudo realizar el check-out. Verifique los datos de la reserva.",
				             "Check Out", wxOK | wxICON_ERROR, this);
			}
		}
		break;
	default:
		wxMessageBox("No se pudo registrar el check-out.",
		             "Check Out", wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnCheckIn(wxCommandEvent& event) {
	OnCheckInReserva(event);
}

void WinHotel::OnCheckOut(wxCommandEvent& event) {
	OnCheckOutReserva(event);
}

void WinHotel::OnFiltrarReservas(wxCommandEvent& event) {
	RefrescarReservas();
}

void WinHotel::OnVerTodasReservas(wxCommandEvent& event) {
	m_txtResBuscar->Clear();
	RefrescarReservas();
}

bool WinHotel::FechasValidasParaOptimizar() const {
	Fecha checkIn = FechaDeCtrl(m_dateResCheckIn);
	Fecha checkOut = FechaDeCtrl(m_dateResCheckOut);
	return checkIn.esValida() && checkOut.esValida() && checkOut > checkIn;
}

// El diálogo de opciones se instancia desde wxfb_project (MyDialog1).
// WinHotel implementa el handler OnOpcionesReserva y la clase derivada DialogOpciones.

void WinHotel::OnOpcionesReserva(wxCommandEvent& event) {
	if (!FechasValidasParaOptimizar()) {
		wxMessageBox(wxString::FromUTF8("Seleccione fechas de check-in y check-out válidas."),
					 "Opciones", wxOK | wxICON_WARNING, this);
		return;
	}

	int cant = m_spinResCantidad->GetValue();
	if (cant <= 0) {
		wxMessageBox(wxString::FromUTF8("Ingrese una cantidad de huéspedes válida."),
					 "Opciones", wxOK | wxICON_WARNING, this);
		return;
	}

	Fecha checkIn = FechaDeCtrl(m_dateResCheckIn);
	Fecha checkOut = FechaDeCtrl(m_dateResCheckOut);

	OptimizadorReservas optimizador(m_gestor);
	Resultado resultado = optimizador.GenerarOpciones(
		static_cast<unsigned int>(cant), checkIn, checkOut);

	DialogOpciones dlg(this);
	dlg.CargarOpciones(resultado.getOpciones());

	if (dlg.ShowModal() != wxID_OK) return;

	size_t idx = dlg.OpcionSeleccionada();
	if (idx >= resultado.getOpciones().size()) return;

	const Propuesta& p = resultado.getOpciones()[idx];

	// Obtener DNI responsable del formulario
	wxString dniTexto = m_txtResDni->GetValue();
	dniTexto.Trim(true).Trim(false);
	if (dniTexto.IsEmpty()) {
		wxMessageBox(wxString::FromUTF8("Ingrese un DNI responsable válido."),
					 "Opciones", wxOK | wxICON_WARNING, this);
		return;
	}
	unsigned long dniLong = 0;
	if (!dniTexto.ToULong(&dniLong)) {
		wxMessageBox(wxString::FromUTF8("El DNI debe ser un número válido."),
					 "Opciones", wxOK | wxICON_WARNING, this);
		return;
	}
	unsigned int dni = static_cast<unsigned int>(dniLong);

	// Fechas del formulario (ya validadas al entrar al handler)

	// Generar un ID de grupo único para esta reserva multi-habitación
	static unsigned int s_nextGrupo = 1;
	unsigned int grupo_id = s_nextGrupo++;

	// Crear una Reserva por cada habitación de la propuesta, todas con el mismo grupo
	unsigned int creadas = 0;
	unsigned int fallidas = 0;
	for (size_t j = 0; j < p.getHabitaciones().size(); ++j) {
		Reserva r(nullptr, p.getHabitaciones()[j]->getNumero(), dni, p.getPersonas()[j], checkIn, checkOut, grupo_id);
		ResultadoOperacion res = m_gestor.AgregarReserva(r);
		if (res == ResultadoOperacion::Correcto) {
			++creadas;
		} else {
			++fallidas;
		}
	}

	RefrescarTodo();

	wxString msg;
	if (fallidas == 0) {
		msg = wxString::Format(
			wxString::FromUTF8("Se crearon %u reserva(s) del grupo %u."),
			creadas, grupo_id);
		wxMessageBox(msg, "Reserva multi-habitación", wxOK | wxICON_INFORMATION, this);
	} else {
		msg = wxString::Format(
			wxString::FromUTF8("Se crearon %u reserva(s) del grupo %u. %u fallaron (verifique disponibilidad y datos)."),
			creadas, grupo_id, fallidas);
		wxMessageBox(msg, "Reserva multi-habitación", wxOK | wxICON_WARNING, this);
	}
}

void WinHotel::OnSeleccionHuesped(wxGridEvent& event) {
	int fila = event.GetRow();
	if (fila < 0) {
		event.Skip();
		return;
	}

	unsigned int dni = 0;
	if (!LeerNumeroDeFila(m_gridHuespedes, fila, dni)) {
		event.Skip();
		return;
	}

	const Huesped* h = m_gestor.BuscarHuesped(dni);
	if (h == nullptr) {
		event.Skip();
		return;
	}

	m_txtHueDni->SetValue(wxString::Format("%u", h->getDni()));
	m_txtHueNombre->SetValue(TextoFijo(h->getNombre(), Huesped::LONGITUD_TEXTO));
	m_txtHueApellido->SetValue(TextoFijo(h->getApellido(), Huesped::LONGITUD_TEXTO));
	m_txtHueCorreo->SetValue(TextoFijo(h->getCorreoElectronico(), Huesped::LONGITUD_TEXTO));

	event.Skip();
}

void WinHotel::OnAgregarHuesped(wxCommandEvent& event) {
	Huesped datos;
	wxString error;
	if (!HuespedDesdeFormulario(datos, error)) {
		wxMessageBox(error, wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		return;
	}

	ResultadoOperacion resultado = m_gestor.AgregarHuesped(datos);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarHuespedes();
		LimpiarFormHuesped();
		wxMessageBox(wxString::FromUTF8("Huésped agregado."), wxString::FromUTF8("Huéspedes"), wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::DatosInvalidos:
		wxMessageBox(wxString::FromUTF8("Los datos del huésped no son válidos."), wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::YaExiste:
		wxMessageBox(wxString::FromUTF8("Ya existe un huésped con ese DNI."), wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox(wxString::FromUTF8("No se pudo agregar el huésped."), wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnModificarHuesped(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridHuespedes);
	unsigned int dni = 0;
	if (fila < 0 || !LeerNumeroDeFila(m_gridHuespedes, fila, dni)) {
		wxMessageBox(wxString::FromUTF8("Seleccione un huésped de la tabla."),
					 wxString::FromUTF8("Modificar huésped"), wxOK | wxICON_WARNING, this);
		return;
	}

	Huesped datos;
	wxString error;
	if (!HuespedDesdeFormulario(datos, error)) {
		wxMessageBox(error, wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		return;
	}

	ResultadoOperacion resultado = m_gestor.ModificarHuesped(dni, datos);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarHuespedes();
		LimpiarFormHuesped();
		wxMessageBox(wxString::FromUTF8("Huésped modificado."), wxString::FromUTF8("Huéspedes"), wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::DatosInvalidos:
		wxMessageBox(wxString::FromUTF8("Los datos del huésped no son válidos o el DNI no se puede cambiar."), wxString::FromUTF8("Datos inválidos"), wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox(wxString::FromUTF8("No se encontró el huésped a modificar."), wxString::FromUTF8("Modificar huésped"), wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox(wxString::FromUTF8("No se pudo modificar el huésped."), wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnEliminarHuesped(wxCommandEvent& event) {
	int fila = FilaSeleccionada(m_gridHuespedes);
	unsigned int dni = 0;
	if (fila < 0 || !LeerNumeroDeFila(m_gridHuespedes, fila, dni)) {
		wxMessageBox(wxString::FromUTF8("Seleccione un huésped de la tabla."),
					 wxString::FromUTF8("Eliminar huésped"), wxOK | wxICON_WARNING, this);
		return;
	}

	ResultadoOperacion resultado = m_gestor.EliminarHuesped(dni);
	switch (resultado) {
	case ResultadoOperacion::Correcto:
		RefrescarHuespedes();
		LimpiarFormHuesped();
		wxMessageBox(wxString::FromUTF8("Huésped eliminado."), wxString::FromUTF8("Huéspedes"), wxOK | wxICON_INFORMATION, this);
		break;
	case ResultadoOperacion::TieneReservas:
		wxMessageBox(wxString::FromUTF8("No se puede eliminar: el cliente tiene reservas asociadas."),
					 wxString::FromUTF8("Eliminar cliente"), wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::TieneDatosAsociados:
		wxMessageBox(wxString::FromUTF8("No se puede eliminar: el cliente tiene estadías asociadas."),
					 wxString::FromUTF8("Eliminar cliente"), wxOK | wxICON_WARNING, this);
		break;
	case ResultadoOperacion::NoExiste:
		wxMessageBox(wxString::FromUTF8("No se encontró el huésped a eliminar."),
					 wxString::FromUTF8("Eliminar huésped"), wxOK | wxICON_WARNING, this);
		break;
	default:
		wxMessageBox(wxString::FromUTF8("No se pudo eliminar el huésped."), wxString::FromUTF8("Error"), wxOK | wxICON_ERROR, this);
		break;
	}
}

void WinHotel::OnLimpiarHuesped(wxCommandEvent& event) {
	LimpiarFormHuesped();
}

void WinHotel::OnBuscarHuesped(wxCommandEvent& event) {
	wxString dniTexto = m_txtHueBuscar->GetValue().Trim().Trim(false);
	
	if (dniTexto.IsEmpty()) {
		wxMessageBox(wxString::FromUTF8("Ingrese un DNI para buscar."),
		             "Buscar", wxOK | wxICON_WARNING, this);
		return;
	}

	const Huesped* huesped = m_gestor.BuscarHuesped(dniTexto.ToStdString());
	
	if (huesped == nullptr) {
		wxMessageBox(wxString::FromUTF8("No existe un huésped con ese DNI."),
		             "Buscar", wxOK | wxICON_INFORMATION, this);
		return;
	}

	RefrescarHuespedes();

	wxString texto = wxString::Format("%u", huesped->getDni());
	for (int fila = 0; fila < m_gridHuespedes->GetNumberRows(); ++fila) {
		if (m_gridHuespedes->GetCellValue(fila, 0) == texto) {
			m_gridHuespedes->ClearSelection();
			m_gridHuespedes->SelectRow(fila);
			m_gridHuespedes->SetGridCursor(fila, 0);
			m_gridHuespedes->MakeCellVisible(fila, 0);
			return;
		}
	}

	wxMessageBox(wxString::FromUTF8("No se pudo ubicar el huésped en la tabla."),
	             "Buscar", wxOK | wxICON_WARNING, this);
}

void WinHotel::OnVerTodosHuespedes(wxCommandEvent& event) {
	m_txtHueBuscar->Clear();
	RefrescarHuespedes();
}

void WinHotel::OnCalcularEstadisticas(wxCommandEvent& event) {
	ActualizarEstadisticas();
}

void WinHotel::OnGenerarComprobante(wxCommandEvent& event) {
	ActualizarEstadisticas();

	int filtro = m_choiceEstTipo->GetSelection();
	if (filtro < 0) filtro = 0;
	FechaHora ahora = ObtenerHoraActualEfectiva();
	Fecha hoy = ahora.getFecha();
	ResumenEstadisticas resumen = m_gestor.CalcularResumen(FiltroDesdeCombo(filtro), hoy);

	wxFileDialog dlg(this, "Guardar comprobante", "", "comprobante.txt",
	                 "Archivos de texto (*.txt)|*.txt",
	                 wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
	if (dlg.ShowModal() != wxID_OK) return;

	std::string ruta = dlg.GetPath().ToStdString();
	std::ofstream out(ruta.c_str());
	if (!out) {
		wxMessageBox("No se pudo crear el archivo.",
		             "Comprobante", wxOK | wxICON_ERROR, this);
		return;
	}

	out << "Comprobante de estadísticas - HotelManager\n";
	out << "Fecha: " << wxDateTime::Now().Format("%d/%m/%Y %H:%M").ToStdString() << "\n";
	out << "Filtro: " << FiltroNombre(filtro).ToStdString() << "\n\n";
	out << "Total de habitaciones: " << resumen.getTotal() << "\n";
	out << "Habitaciones disponibles: " << resumen.getDisponibles() << "\n";
	out << "Reservas cargadas: " << resumen.getReservas() << "\n";
	out << "Estadias activas: " << resumen.getEstadiasActivas() << "\n";
	out << "Huespedes hospedados: " << resumen.getHuespedesHospedados() << "\n";
	out << std::fixed << std::setprecision(2);
	out << "Ingresos estimados: $" << resumen.getIngresos() << "\n";
	out << "Ingresos cobrados: $" << resumen.getIngresosCobrados() << "\n";
	out << "Saldo pendiente: $" << resumen.getSaldoPendiente() << "\n\n";

	out << "Detalle de reservas\n";
	out << "Habitacion\tDNI\tCheck-in\tCheck-out\tNoches\tTotal\tPagado\tSaldo\tEstado\n";

	for (const Reserva& r : m_gestor.getReservas()) {
		Habitacion* h = m_gestor.BuscarHabitacion(r.getNumeroHabitacion());
		if (h == nullptr || !CoincideFiltroTipo(h, filtro)) continue;

		out << r.getNumeroHabitacion() << "\t"
		    << r.getDniResponsable() << "\t"
		    << FechaAString(r.getFechaInicio()).ToStdString() << "\t"
		    << FechaAString(r.getFechaSalida()).ToStdString() << "\t"
		    << r.CalcularNoches() << "\t"
		    << r.CalcularTotal() << "\t"
		    << m_gestor.TotalPagadoReserva(r.getIdReserva()) << "\t"
		    << m_gestor.SaldoPendienteReserva(r.getIdReserva()) << "\t"
		    << EstadoReservaAString(r.Estado(ahora)) << "\n";
	}

	out << "\nEstadias\n";
	out << "Reserva\tHabitacion\tCheck-in\tCheck-out\tEstado\tHuespedes\tNombres\n";
	for (const Estadia& e : m_gestor.getEstadias()) {
		Habitacion* h = m_gestor.BuscarHabitacion(e.getNumeroHabitacion());
		if (h == nullptr || !CoincideFiltroTipo(h, filtro)) continue;

		std::string nombres;
		const auto& noms = e.getNombresHuespedes();
		for (size_t i = 0; i < noms.size(); ++i) {
			if (i > 0) nombres += ", ";
			nombres += noms[i];
		}
		if (nombres.empty()) nombres = "(sin nombres)";

		out << e.getIdReserva() << "\t"
		    << e.getNumeroHabitacion() << "\t"
		    << FechaAString(e.getFechaCheckIn()).ToStdString() << "\t"
		    << (e.getFechaCheckOut().esValida() ? FechaAString(e.getFechaCheckOut()).ToStdString() : std::string("-")) << "\t"
		    << EstadoEstadiaAString(e.getEstado()) << "\t"
		    << e.getCantidadHuespedes() << "\t"
		    << nombres << "\n";
	}

	out << "\nPagos\n";
	out << "Reserva\tFecha\tMonto\tMetodo\tTipo\tUsuario\n";
	for (const Pago& p : m_gestor.getPagos()) {
		const Reserva* r = m_gestor.BuscarReservaPorId(p.getIdReserva());
		if (r == nullptr) continue;
		Habitacion* h = m_gestor.BuscarHabitacion(r->getNumeroHabitacion());
		if (h == nullptr || !CoincideFiltroTipo(h, filtro)) continue;

		out << p.getIdReserva() << "\t"
		    << FechaAString(p.getFecha()).ToStdString() << "\t"
		    << p.getMonto() << "\t"
		    << MetodoPagoAString(p.getMetodo()) << "\t"
		    << TipoPagoAString(p.getTipo()) << "\t"
		    << p.getUsuario() << "\n";
	}

	out.close();
	if (!out) {
		wxMessageBox(wxString::FromUTF8("Ocurrió un error al escribir el archivo."),
		             "Comprobante", wxOK | wxICON_ERROR, this);
		return;
	}

	wxMessageBox("Comprobante generado en:\n" + dlg.GetPath(),
	             "Comprobante", wxOK | wxICON_INFORMATION, this);
}

void WinHotel::OnExportarClientesExcel(wxCommandEvent& event) {
	std::vector<GestorHotel::InfoHuespedGrid> clientes = m_gestor.ObtenerInfoHuespedesGrid();

	wxFileDialog dlg(this, wxString::FromUTF8("Exportar clientes"), "", "clientes.csv",
	                 "CSV (*.csv)|*.csv|Excel (*.xls)|*.xls",
	                 wxFD_SAVE | wxFD_OVERWRITE_PROMPT);
	if (dlg.ShowModal() != wxID_OK) return;

	wxString ruta = dlg.GetPath();

	// 1) Intentar con la clase pedida (wxExcelManipulator / OLE Excel).
	//    Requiere Microsoft Excel en Windows.
	wxExcelManipulator xls(wxT(""), false);
	if (xls.IsOpen()) {
		xls.SetValue(1, 1, wxString::FromUTF8("DNI"));
		xls.SetValue(1, 2, wxString::FromUTF8("Apellido"));
		xls.SetValue(1, 3, wxString::FromUTF8("Nombre"));
		xls.SetValue(1, 4, wxString::FromUTF8("Correo electrónico"));
		xls.SetValue(1, 5, wxString::FromUTF8("Cant. reservas"));
		xls.SetValue(1, 6, wxString::FromUTF8("Cant. estadías"));

		int fila = 2;
		for (const auto& c : clientes) {
			xls.SetValue(fila, 1, static_cast<int>(c.dni));
			xls.SetValue(fila, 2, wxString::FromUTF8(c.apellido.c_str()));
			xls.SetValue(fila, 3, wxString::FromUTF8(c.nombre.c_str()));
			xls.SetValue(fila, 4, wxString::FromUTF8(c.correo.c_str()));
			xls.SetValue(fila, 5, static_cast<int>(c.cantReservas));
			xls.SetValue(fila, 6, static_cast<int>(c.cantEstadias));
			++fila;
		}

		xls.SaveAs(ruta);
		xls.Close();

		wxMessageBox(
			wxString::Format(wxString::FromUTF8("Se exportaron %zu cliente(s) a:\n%s"),
			                 clientes.size(), ruta.c_str()),
			wxString::FromUTF8("Exportar clientes"),
			wxOK | wxICON_INFORMATION, this);
		return;
	}

	// 2) Fallback sin Excel: CSV (;) compatible con LibreOffice/Excel.
	std::ofstream out(ruta.ToStdString().c_str(), std::ios::binary);
	if (!out) {
		wxMessageBox(wxString::FromUTF8("No se pudo crear el archivo."),
		             wxString::FromUTF8("Exportar clientes"), wxOK | wxICON_ERROR, this);
		return;
	}

	auto csv = [](const std::string& s) {
		std::string r;
		r.reserve(s.size() + 2);
		r.push_back('"');
		for (char ch : s) {
			if (ch == '"') r += "\"\"";
			else r.push_back(ch);
		}
		r.push_back('"');
		return r;
	};

	// BOM UTF-8 para acentos en Excel.
	out << "\xEF\xBB\xBF";
	out << "DNI;Apellido;Nombre;Correo electronico;Cant. reservas;Cant. estadias\n";
	for (const auto& c : clientes) {
		out << c.dni << ';'
		    << csv(c.apellido) << ';'
		    << csv(c.nombre) << ';'
		    << csv(c.correo) << ';'
		    << c.cantReservas << ';'
		    << c.cantEstadias << "\n";
	}
	out.close();
	if (!out) {
		wxMessageBox(wxString::FromUTF8("Ocurrió un error al escribir el archivo."),
		             wxString::FromUTF8("Exportar clientes"), wxOK | wxICON_ERROR, this);
		return;
	}

	wxMessageBox(
		wxString::Format(wxString::FromUTF8("Se exportaron %zu cliente(s) a:\n%s\n\n(Generado sin Excel, en formato CSV compatible.)"),
		                 clientes.size(), ruta.c_str()),
		wxString::FromUTF8("Exportar clientes"),
		wxOK | wxICON_INFORMATION, this);
}

// ==================== Implementación de WinHotel::DialogOpciones ====================

WinHotel::DialogOpciones::DialogOpciones(wxWindow* parent)
	: MyDialog1(parent), m_seleccionada(static_cast<size_t>(-1)) {
}

void WinHotel::DialogOpciones::CargarOpciones(const std::vector<Propuesta>& opciones) {
	auto setValor = [](wxStaticText* ctrl, const wxString& val) {
		if (ctrl) ctrl->SetLabel(val);
	};
	auto setGuion = [](wxStaticText* ctrl) {
		if (ctrl) ctrl->SetLabel(wxT("-"));
	};

	auto llenarOpcion = [&](size_t idx,
							wxStaticText* txtTipo, wxStaticText* txtHab, wxStaticText* txtPers,
							wxStaticText* txtCap, wxStaticText* txtOcup, wxStaticText* txtNoches,
							wxStaticText* txtPrecio) {
		if (idx >= opciones.size()) {
			setGuion(txtTipo); setGuion(txtHab); setGuion(txtPers);
			setGuion(txtCap); setGuion(txtOcup); setGuion(txtNoches);
			setGuion(txtPrecio);
			return;
		}
		const Propuesta& p = opciones[idx];
		setValor(txtTipo, p.getPiso() == 0 ? wxT("Varios pisos") : wxString::Format(wxT("Piso %u"), p.getPiso()));

		wxString habs;
		for (size_t j = 0; j < p.getHabitaciones().size(); ++j) {
			if (j > 0) habs += wxT(", ");
			habs += wxString::Format(wxT("%u"), p.getHabitaciones()[j]->getNumero());
		}
		setValor(txtHab, habs);

		wxString pers;
		for (size_t j = 0; j < p.getPersonas().size(); ++j) {
			if (j > 0) pers += wxT(", ");
			pers += wxString::Format(wxT("%u"), p.getPersonas()[j]);
		}
		setValor(txtPers, pers);

		setValor(txtCap, wxString::Format(wxT("%u"), p.getCapacidadTotal()));
		setValor(txtOcup, wxString::Format(wxT("%.1f%%"), p.getPorcentajeOcupacion()));
		setValor(txtNoches, wxString::Format(wxT("%u"), p.getNoches()));
		setValor(txtPrecio, wxString::Format(wxT("$%.2f"), p.getPrecioTotalPeriodo()));
	};

	llenarOpcion(0, m_staticText41, m_staticText43, m_staticText45,
				 m_staticText47, m_staticText36, m_staticText38, m_staticText40);
	llenarOpcion(1, m_staticText411, m_staticText431, m_staticText451,
				 m_staticText471, m_staticText361, m_staticText381, m_staticText401);
	llenarOpcion(2, m_staticText412, m_staticText432, m_staticText452,
				 m_staticText472, m_staticText362, m_staticText382, m_staticText402);
}

void WinHotel::DialogOpciones::OnSeleccionar1(wxCommandEvent& event) {
	m_seleccionada = 0;
	EndModal(wxID_OK);
}

void WinHotel::DialogOpciones::OnSeleccionar2(wxCommandEvent& event) {
	m_seleccionada = 1;
	EndModal(wxID_OK);
}

void WinHotel::DialogOpciones::OnSeleccionar3(wxCommandEvent& event) {
	m_seleccionada = 2;
	EndModal(wxID_OK);
}

// ==================== Implementación del Simulador de Tiempo ====================

void WinHotel::OnSimPlay(wxCommandEvent& event) {
	if (!m_simuladorIniciado) {
		m_simulador.SetAhora(FechaHora::Ahora());
		m_simuladorIniciado = true;
	}
	m_simulador.Iniciar();
	ActualizarRelojSimulado();
	btnSimPlay->Enable(false);
	btnSimPausa->Enable(true);
}

void WinHotel::OnSimPausa(wxCommandEvent& event) {
	m_simulador.Detener();
	ActualizarRelojSimulado();
	btnSimPlay->Enable(true);
	btnSimPausa->Enable(false);
}

void WinHotel::OnSimVelocidad(wxCommandEvent& event) {
	int seleccion = m_choiceSimVelocidad->GetSelection();
	unsigned int velocidad = 1;
	switch (seleccion) {
		case 0: velocidad = 1; break;
		case 1: velocidad = 6; break;
		case 2: velocidad = 60; break;
		case 3: velocidad = 3600; break;
		default: velocidad = 1; break;
	}
	m_simulador.SetVelocidad(velocidad);
}

void WinHotel::OnTimerSimulador(wxTimerEvent& event) {
	// Timer real: mantiene el reloj visible y verifica vencimientos aunque el
	// simulador este pausado. Si el simulador esta en marcha, su callback
	// tambien llama a VerificarVencimientosReservas(); la funcion es idempotente.
	ActualizarRelojSimulado();
	VerificarVencimientosReservas();
}

void WinHotel::ActualizarRelojSimulado() {
	FechaHora ahora = ObtenerHoraActualEfectiva();
	m_lblSimFechaHora->SetLabel(wxString::FromUTF8(ahora.toString().c_str()));
}

void WinHotel::VerificarVencimientosReservas() {
	if (m_verificandoVencimientos) return;
	m_verificandoVencimientos = true;

	FechaHora ahora = ObtenerHoraActualEfectiva();

	// 1. Baja automatica a las 15:00 del dia de check-in si no hubo check-in.
	std::vector<unsigned int> paraBaja = m_gestor.ReservasParaBajaPorVencimiento(ahora);
	unsigned int bajas = 0;
	std::vector<wxString> detalleBajas;
	for (unsigned int id : paraBaja) {
		const Reserva* r = m_gestor.BuscarReservaPorId(id);
		if (r == nullptr) continue;

		wxString detalle = wxString::Format(
			"Habitacion %u, DNI %u, salida %s",
			r->getNumeroHabitacion(), r->getDniResponsable(),
			FechaAString(r->getFechaSalida()).c_str());
		detalleBajas.push_back(detalle);
		++bajas;
	}
	m_gestor.ProcesarBajasVencimiento(ahora);

	if (bajas > 0) {
		RefrescarTodo();
		m_gestor.GuardarEnArchivo();

		wxString mensaje = wxString::Format(
			"Se dieron de baja automaticamente %u reserva(s) porque no se "
			"registro el check-in antes de las 15:00.\n\n", bajas);
		for (const wxString& detalle : detalleBajas) {
			mensaje += "- " + detalle + "\n";
		}
		mensaje += "\nLa(s) habitacion(es) quedan libres. Si habia pagos "
		           "registrados, el importe queda retenido y no se reintegra.";

		wxMessageBox(mensaje, "Reservas vencidas", wxOK | wxICON_WARNING, this);
	}

	// 2. Aviso desde las 10:00 del día de check-in, una sola vez por reserva.
	std::vector<unsigned int> paraAviso = m_gestor.ReservasParaAvisoVencimiento(ahora);
	for (unsigned int id : paraAviso) {
		if (m_reservasNotificadasVencimiento.find(id) !=
		    m_reservasNotificadasVencimiento.end()) {
			continue;
		}
		m_reservasNotificadasVencimiento.insert(id);
		MostrarAvisoVencimiento(id);
	}

	// 3. Reservas finalizadas sin check-in: preguntar si se dan de baja.
	std::vector<unsigned int> finalizadas = m_gestor.ReservasFinalizadasSinCheckIn(ahora);
	for (unsigned int id : finalizadas) {
		if (m_reservasNoShowMantenidas.find(id) !=
		    m_reservasNoShowMantenidas.end()) {
			continue;
		}
		MostrarDialogoNoShowFinalizada(id);
	}

	// 4. Estadias con fecha de salida vencida sin check-out.
	std::vector<size_t> vencidasCheckout =
		m_gestor.ReservasConEstadiaVencidaSinCheckOut(ahora.getFecha());
	for (size_t idx : vencidasCheckout) {
		if (idx >= m_gestor.getReservas().size()) continue;
		unsigned int id = m_gestor.getReservas()[idx].getIdReserva();
		if (m_estadiasNotificadasVencidas.find(id) !=
		    m_estadiasNotificadasVencidas.end()) {
			continue;
		}
		m_estadiasNotificadasVencidas.insert(id);
		MostrarDialogoEstadiaVencida(idx);
	}

	m_verificandoVencimientos = false;
}

void WinHotel::MostrarAvisoVencimiento(unsigned int idReserva) {
	const Reserva* r = m_gestor.BuscarReservaPorId(idReserva);
	if (r == nullptr) return;

	wxString mensaje = wxString::Format(
		wxString::FromUTF8(
			"La reserva de la habitacion %u (DNI %u) vence hoy a las 15:00.\n\n"
			"Si no se registra el check-in antes de las 15:00, la reserva se dará "
			"de baja automáticamente.\n"
			"Si la reserva tiene pagos registrados, el importe no se reintegra."),
		r->getNumeroHabitacion(), r->getDniResponsable());

	wxMessageBox(mensaje, wxString::FromUTF8("Aviso de vencimiento"), wxOK | wxICON_WARNING, this);
}

void WinHotel::MostrarDialogoNoShowFinalizada(unsigned int idReserva) {
	const Reserva* r = m_gestor.BuscarReservaPorId(idReserva);
	if (r == nullptr) return;

	float pagado = m_gestor.TotalPagadoReserva(idReserva);
	wxString mensaje = wxString::Format(
		"La reserva de la habitacion %u (DNI %u) finalizo sin que se "
		"registrara el check-in.\n\n"
		"Salida prevista: %s\n"
		"Pagos registrados: $%.2f\n\n"
		"Si se da de baja, la reserva se elimina y la habitacion queda libre. "
		"Los pagos no se reintegran.",
		r->getNumeroHabitacion(), r->getDniResponsable(),
		FechaAString(r->getFechaSalida()).c_str(), pagado);

	wxMessageDialog dlg(this, mensaje, "Reserva finalizada sin check-in",
	                    wxYES_NO | wxICON_WARNING);
	dlg.SetYesNoLabels("Dar de baja", "Mantener");

	if (dlg.ShowModal() == wxID_YES) {
		if (m_gestor.EliminarReservaNoShow(idReserva) ==
		    ResultadoOperacion::Correcto) {
			m_reservasNotificadasVencimiento.erase(idReserva);
			m_reservasNoShowMantenidas.erase(idReserva);
			RefrescarTodo();
			m_gestor.GuardarEnArchivo();
			wxMessageBox("Reserva dada de baja. La habitacion queda libre.",
			             "Reserva finalizada sin check-in",
			             wxOK | wxICON_INFORMATION, this);
		} else {
			wxMessageBox("No se pudo dar de baja la reserva.",
			             "Reserva finalizada sin check-in",
			             wxOK | wxICON_ERROR, this);
		}
	} else {
		m_reservasNoShowMantenidas.insert(idReserva);
	}
}

FechaHora WinHotel::ObtenerHoraActualEfectiva() const {
	// Antes de iniciar el simulador se usa la hora real. Una vez iniciado,
	// la hora simulada queda congelada al pausar, igual que el reloj visible.
	if (m_simuladorIniciado) {
		return m_simulador.GetAhora();
	}
	return FechaHora::Ahora();
}

void WinHotel::MostrarDialogoVencimiento(size_t indiceReserva) {
	const Reserva& r = m_gestor.getReservas()[indiceReserva];

	DialogVencimientoReserva dlg(this, r);
	if (dlg.ShowModal() != wxID_OK) return;

	if (dlg.getResultado() == 1) {
		// Dar de baja
		if (m_gestor.BuscarEstadiaPorReserva(r.getIdReserva()) == nullptr) {
			m_gestor.EliminarReserva(indiceReserva);
		} else {
			wxMessageBox(wxString::Format(wxT("No se puede dar de baja: la reserva %u tiene estadía asociada."),
				r.getNumeroHabitacion()), "Baja de reserva", wxOK | wxICON_WARNING, this);
		}
	} else if (dlg.getResultado() == 2) {
		// Extender check-in (late check-in)
		m_gestor.ExtenderCheckIn(r.getIdReserva(), dlg.getNuevaHoraLimite(), dlg.getPrecioLate());
		wxMessageBox(wxString::Format(wxT("Check-in extendido para la reserva de habitación %u.\nNueva hora límite: %u:00.\nPrecio late check-in: $%.2f"),
			r.getNumeroHabitacion(), dlg.getNuevaHoraLimite(), dlg.getPrecioLate()),
			"Extender check-in", wxOK | wxICON_INFORMATION, this);
	}
}

// ==================== Implementación de DialogVencimientoReserva ====================

WinHotel::DialogVencimientoReserva::DialogVencimientoReserva(wxWindow* parent, const Reserva& reserva)
	: wxDialog(parent, wxID_ANY, wxT("Reserva vencida - Acciones"),
			   wxDefaultPosition, wxSize(400, 300),
			   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
	  m_resultado(0), m_esLateCheckin(false), m_nuevaHoraLimite(0), m_precioLate(0.0f) {

	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);

	sizer->Add(new wxStaticText(this, wxID_ANY,
		wxString::Format(wxT("La reserva de la habitación %u ha vencido su período de validez."),
			reserva.getNumeroHabitacion())),
		 0, wxALL, 10);

	sizer->Add(new wxStaticText(this, wxID_ANY,
		wxString::Format(wxT("DNI: %u\nCheck-in programado: %s\nHora límite: %u:00"),
			reserva.getDniResponsable(),
			wxString::FromUTF8(reserva.getFechaInicio().toString().c_str()).c_str(),
			reserva.getHoraLimiteCheckIn())),
		 0, wxALL, 10);

	wxBoxSizer* btnSizer = new wxBoxSizer(wxHORIZONTAL);

	wxButton* btnBaja = new wxButton(this, wxID_ANY, wxT("Dar de baja"));
	btnSizer->Add(btnBaja, 0, wxALL, 5);

	wxButton* btnExtender = new wxButton(this, wxID_ANY, wxT("Extender check-in"));
	btnSizer->Add(btnExtender, 0, wxALL, 5);

	wxButton* btnCancelar = new wxButton(this, wxID_CANCEL, wxT("Cancelar"));
	btnSizer->Add(btnCancelar, 0, wxALL, 5);

	sizer->Add(btnSizer, 0, wxALIGN_CENTER | wxALL, 10);

	// Opciones de late check-in (inicialmente ocultas)
	m_staticTextLate = new wxStaticText(this, wxID_ANY, wxT("Extender hasta:"));
	m_staticTextLate->Hide();
	sizer->Add(m_staticTextLate, 0, wxALL, 5);

	m_choiceLate = new wxChoice(this, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0, NULL, 0);
	m_choiceLate->Append(wxT("15:00"));
	m_choiceLate->Append(wxT("16:00"));
	m_choiceLate->SetSelection(0);
	m_choiceLate->Hide();
	sizer->Add(m_choiceLate, 0, wxALL, 5);

	sizer->Add(new wxStaticText(this, wxID_ANY, wxT("Precio late check-in: $")),
		0, wxALL, 5);
	m_txtPrecioLate = new wxTextCtrl(this, wxID_ANY, wxT("0.00"));
	m_precioLate = reserva.getPrecioNoche() * 0.10f;
	m_txtPrecioLate->SetValue(wxString::Format(wxT("%.2f"), m_precioLate));
	m_txtPrecioLate->Hide();
	sizer->Add(m_txtPrecioLate, 0, wxALL, 5);

	SetSizer(sizer);
	Layout();
	Fit();
	Centre();

	btnBaja->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
				  [this](wxCommandEvent&) {
					  m_resultado = 1;
					  EndModal(wxID_OK);
				  });

	btnExtender->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
					  [this](wxCommandEvent&) {
						  m_esLateCheckin = true;
						  m_nuevaHoraLimite = (m_choiceLate->GetSelection() == 0) ? 15 : 16;
						  wxString precioStr = m_txtPrecioLate->GetValue();
						  double precioDbl = 0.0;
						  precioStr.ToDouble(&precioDbl);
						  m_precioLate = static_cast<float>(precioDbl);
						  m_resultado = 2;
						  EndModal(wxID_OK);
					  });

	btnCancelar->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
					  [this](wxCommandEvent&) {
						  m_resultado = 0;
						  EndModal(wxID_CANCEL);
					  });
}




// ==================== DialogEstadiaVencida ====================

void WinHotel::MostrarDialogoEstadiaVencida(size_t indiceReserva) {
	const Reserva& r = m_gestor.getReservas()[indiceReserva];
	unsigned int idReserva = r.getIdReserva();
	const Estadia* estadia = m_gestor.BuscarEstadiaPorReserva(idReserva);
	if (!estadia) return;

		// Pre-formatear strings para el diálogo
	wxString checkInStr = FechaAString(estadia->getFechaCheckIn());
	wxString salidaProgStr = FechaAString(r.getFechaSalida());
	Fecha hoy = ObtenerHoraActualEfectiva().getFecha();
	wxString hoyStr = FechaAString(hoy);
	Fecha sugerida = r.getFechaSalida();
	if (hoy > sugerida) sugerida = hoy;
	sugerida = sugerida.SumarDias(1);
	wxString sugeridaStr = FechaAString(sugerida);

	DialogEstadiaVencida dlg(this, r, *estadia, checkInStr, salidaProgStr, hoyStr, sugeridaStr);
	if (dlg.ShowModal() != wxID_OK) return;

	if (dlg.getResultado() == 1) {
		// Extender estadía
		Fecha nuevaSalida = dlg.getNuevaFechaSalida();
		ResultadoOperacion resultado = m_gestor.ModificarReservaSalida(indiceReserva, nuevaSalida);
		if (resultado == ResultadoOperacion::Correcto) {
			wxMessageBox(wxString::Format(wxT("Fecha de salida extendida al %s para la habitación %u."),
				FechaAString(nuevaSalida).c_str(), r.getNumeroHabitacion()),
				"Extender estadía", wxOK | wxICON_INFORMATION, this);
			m_estadiasNotificadasVencidas.erase(idReserva);
			RefrescarTodo();
		} else {
			wxString errStr;
			switch (resultado) {
				case ResultadoOperacion::DatosInvalidos: errStr = wxString::FromUTF8("Datos inválidos"); break;
				case ResultadoOperacion::NoExiste: errStr = "No existe"; break;
				case ResultadoOperacion::YaExiste: errStr = "Ya existe"; break;
				case ResultadoOperacion::TieneReservas: errStr = "Tiene reservas"; break;
				case ResultadoOperacion::TieneDatosAsociados: errStr = "Tiene datos asociados"; break;
				default: errStr = "Error desconocido"; break;
			}
			wxMessageBox(wxString::Format(wxT("No se pudo extender la estadía: %s"), errStr.c_str()),
				"Extender estadía", wxOK | wxICON_ERROR, this);
		}
	} else if (dlg.getResultado() == 2) {
		// Check-out ahora para la reserva que origino el aviso.
		CheckOutReserva(indiceReserva);
	}
}

// Implementación del diálogo anidado DialogEstadiaVencida
WinHotel::DialogEstadiaVencida::DialogEstadiaVencida(
	wxWindow* parent, const Reserva& reserva, const Estadia& estadia,
	const wxString& checkInStr, const wxString& salidaProgStr,
	const wxString& hoyStr, const wxString& sugeridaStr)
	: wxDialog(parent, wxID_ANY, wxT("Estadía con salida vencida"),
			   wxDefaultPosition, wxSize(450, 300),
			   wxDEFAULT_DIALOG_STYLE | wxRESIZE_BORDER),
	  m_resultado(0), m_nuevaFechaSalida() {
	
	wxBoxSizer* sizer = new wxBoxSizer(wxVERTICAL);
	
	sizer->Add(new wxStaticText(this, wxID_ANY,
		wxString::Format(wxT("La estadía de la habitación %u ha superado su fecha de salida programada."),
			reserva.getNumeroHabitacion())),
		 0, wxALL, 10);
	
	sizer->Add(new wxStaticText(this, wxID_ANY,
		wxString::Format(wxT("DNI: %u\nCheck-in: %s\nSalida programada: %s\nSalida real: %s"),
			reserva.getDniResponsable(),
			checkInStr.c_str(),
			salidaProgStr.c_str(),
			hoyStr.c_str())),
		 0, wxALL, 10);
	
	// Selector de nueva fecha de salida
	sizer->Add(new wxStaticText(this, wxID_ANY, wxT("Nueva fecha de salida:")),
		0, wxALL, 5);
	m_datePicker = new wxDatePickerCtrl(this, wxID_ANY, wxDefaultDateTime,
		wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT);
	// Usar la fecha sugerida pre-calculada
	unsigned int d = 1, m = 1, a = 2000;
	if (sscanf(sugeridaStr.mb_str(), "%u/%u/%u", &d, &m, &a) == 3) {
		m_datePicker->SetValue(wxDateTime(d, static_cast<wxDateTime::Month>(m - 1), a));
	}
	sizer->Add(m_datePicker, 0, wxALL | wxEXPAND, 5);
	
	wxBoxSizer* btnSizer = new wxBoxSizer(wxHORIZONTAL);
	
	wxButton* btnExtender = new wxButton(this, wxID_ANY, wxT("Extender estadía"));
	btnSizer->Add(btnExtender, 0, wxALL, 5);
	
	wxButton* btnCheckoutAhora = new wxButton(this, wxID_ANY, wxT("Check-out ahora"));
	btnSizer->Add(btnCheckoutAhora, 0, wxALL, 5);
	
	wxButton* btnCancelar = new wxButton(this, wxID_CANCEL, wxT("Cancelar"));
	btnSizer->Add(btnCancelar, 0, wxALL, 5);
	
	sizer->Add(btnSizer, 0, wxALIGN_CENTER | wxALL, 10);
	
	SetSizer(sizer);
	Layout();
	Fit();
	Centre();
	
	btnExtender->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
					  [this](wxCommandEvent&) {
						  wxDateTime dt = m_datePicker->GetValue();
						  m_nuevaFechaSalida = Fecha(dt.GetDay(), static_cast<unsigned int>(dt.GetMonth() + 1), dt.GetYear());
						  if (!m_nuevaFechaSalida.esValida()) {
							  wxMessageBox(wxT("Fecha inválida."), wxT("Error"), wxOK | wxICON_ERROR, this);
							  return;
						  }
						  m_resultado = 1;
						  EndModal(wxID_OK);
					  });
	
	btnCheckoutAhora->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
						   [this](wxCommandEvent&) {
							   m_resultado = 2;
							   EndModal(wxID_OK);
						   });
	
	btnCancelar->Bind(wxEVT_COMMAND_BUTTON_CLICKED,
					  [this](wxCommandEvent&) {
						  m_resultado = 0;
						  EndModal(wxID_CANCEL);
					  });
}
