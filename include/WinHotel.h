#ifndef WINHOTEL_H
#define WINHOTEL_H

#include "wxfb_project.h"   // trae winPrincipal y todos los controles
#include "GestorHotel.h"
#include "OptimizadorReservas.h"
#include "Sesion.h"
#include "Simulador.h"
#include "FechaHora.h"
#include <wx/timer.h>
#include <vector>
#include <set>

class WinHotel : public winPrincipal {
public:
	WinHotel(wxWindow* parent = NULL, Sesion& sesion = *new Sesion());
	~WinHotel() override;
	
private:
	Sesion& m_sesion;
	GestorHotel m_gestor;
	
	// fila visible del grid de reservas -> índice real en m_gestor.getReservas()
	std::vector<size_t> m_filasReservas;
	// número de habitación de cada ítem del combo de reservas
	std::vector<unsigned int> m_comboHabitaciones;

	// Indica si la tabla de habitaciones debe aplicar el filtro por fechas.
	bool m_filtroRangoActivo;
	
	// --- Simulador de tiempo ---
	Simulador m_simulador;
	bool m_simuladorIniciado;
	wxTimer* m_timerSimulador;
	std::set<unsigned int> m_reservasNotificadasVencimiento; // IDs ya notificadas a las 12:00
	std::set<unsigned int> m_reservasNoShowMantenidas;        // no-show que el usuario decidio mantener
	std::set<unsigned int> m_estadiasNotificadasVencidas;     // check-out vencido ya notificado
	bool m_verificandoVencimientos;
	
	// helpers
	void ConfigurarGrids();
	void CargarDatosIniciales();
	void RefrescarHabitaciones();
	void RefrescarHuespedes();
	void RefrescarReservas();
	void RefrescarComboReservas();
	void RefrescarTodo();
	
	void LimpiarFormHabitacion();
	void LimpiarFormHuesped();
	void LimpiarFormReserva();
	void ActualizarModoEdicionReserva(bool editando);
	void ActualizarTotalReserva();
	
	Fecha FechaDeCtrl(wxDatePickerCtrl* ctrl) const;
	void  FechaACtrl(const Fecha& f, wxDatePickerCtrl* ctrl);
	wxString FechaAString(const Fecha& f) const;

	void InicializarFiltroFechas();
	bool RangoFiltroHabitaciones(Fecha& desde, Fecha& hasta) const;
	unsigned int HuespedesFiltroHabitaciones() const;
	
	void ActualizarHabilitacionSuite();
	void ActualizarEstadisticas();
	bool HuespedDesdeFormulario(Huesped& datos, wxString& error) const;
	bool FechasValidasParaOptimizar() const;
	void AplicarPermisosDeSesion();
	void OnResDniTexto(wxCommandEvent& event);
	void ActualizarOpcionesDni(const wxString& texto, bool abrir);
	bool m_actualizandoDni;
	
	// overrides: misma firma que en wxfb_project.h + override para implementar los virtuales
	void OnGuardar(wxCommandEvent& event) override;
	void OnCargar(wxCommandEvent& event) override;
	void OnSalir(wxCommandEvent& event) override;
	
	void OnSeleccionHabitacion(wxGridEvent& event) override;
	void OnTipoHabitacionChanged(wxCommandEvent& event) override;
	void OnAgregarHabitacion(wxCommandEvent& event) override;
	void OnModificarHabitacion(wxCommandEvent& event) override;
	void OnEliminarHabitacion(wxCommandEvent& event) override;
	void OnLimpiarHabitacion(wxCommandEvent& event) override;
	void OnBuscarHabitacion(wxCommandEvent& event) override;
	void OnFiltrarHabitaciones(wxCommandEvent& event) override;
	void OnVerTodasHabitaciones(wxCommandEvent& event) override;
	
	void OnSeleccionReserva(wxGridEvent& event) override;
	void OnCrearReserva(wxCommandEvent& event) override;
	void OnOpcionesReserva(wxCommandEvent& event);
	void OnCalcularTotalReserva(wxCommandEvent& event) override;
	void OnEliminarReserva(wxCommandEvent& event) override;
	void OnModificarReserva(wxCommandEvent& event) override;
	void OnRegistrarPago(wxCommandEvent& event);
	// Nombres usados por la versión generada actual y por el .fbp (OnCheckIn /
	// OnCheckOut). Se mantienen ambos para que regenerar la GUI no rompa la app.
	void OnCheckInReserva(wxCommandEvent& event);
	void OnCheckOutReserva(wxCommandEvent& event);
	void CheckOutReserva(size_t indice);
	void OnCheckIn(wxCommandEvent& event);
	void OnCheckOut(wxCommandEvent& event);
	void OnFiltrarReservas(wxCommandEvent& event) override;
	void OnVerTodasReservas(wxCommandEvent& event) override;
	
	void OnSeleccionHuesped(wxGridEvent& event) override;
	void OnAgregarHuesped(wxCommandEvent& event) override;
	void OnModificarHuesped(wxCommandEvent& event) override;
	void OnEliminarHuesped(wxCommandEvent& event) override;
	void OnLimpiarHuesped(wxCommandEvent& event) override;
	void OnBuscarHuesped(wxCommandEvent& event) override;
	void OnVerTodosHuespedes(wxCommandEvent& event) override;
	
	void OnCalcularEstadisticas(wxCommandEvent& event) override;
	void OnGenerarComprobante(wxCommandEvent& event) override;
	void OnExportarClientesExcel(wxCommandEvent& event) override;

	// --- Simulador de tiempo ---
	void OnSimPlay(wxCommandEvent& event) override;
	void OnSimPausa(wxCommandEvent& event) override;
	void OnSimVelocidad(wxCommandEvent& event) override;
	void OnTimerSimulador(wxTimerEvent& event);
	void ActualizarRelojSimulado();
	void VerificarVencimientosReservas();
	void MostrarAvisoVencimiento(unsigned int idReserva);
	void MostrarDialogoNoShowFinalizada(unsigned int idReserva);
	void MostrarDialogoVencimiento(size_t indiceReserva);
	void MostrarDialogoEstadiaVencida(size_t indiceReserva);
	FechaHora ObtenerHoraActualEfectiva() const;

	// Diálogo de vencimiento de reserva
	class DialogVencimientoReserva : public wxDialog {
	public:
		DialogVencimientoReserva(wxWindow* parent, const Reserva& reserva);
		int getResultado() const { return m_resultado; }
		bool getEsLateCheckin() const { return m_esLateCheckin; }
		unsigned int getNuevaHoraLimite() const { return m_nuevaHoraLimite; }
		float getPrecioLate() const { return m_precioLate; }

	private:
		int m_resultado;        // 0=cancelar, 1=baja, 2=extender
		bool m_esLateCheckin;
		unsigned int m_nuevaHoraLimite;
		float m_precioLate;
		wxStaticText* m_staticTextLate;
		wxChoice* m_choiceLate;
		wxTextCtrl* m_txtPrecioLate;
	};

	// Diálogo para estadía con fecha de salida vencida
	class DialogEstadiaVencida : public wxDialog {
	public:
		DialogEstadiaVencida(wxWindow* parent, const Reserva& reserva, const Estadia& estadia,
		                     const wxString& checkInStr, const wxString& salidaProgStr,
		                     const wxString& hoyStr, const wxString& sugeridaStr);
		int getResultado() const { return m_resultado; }
		Fecha getNuevaFechaSalida() const { return m_nuevaFechaSalida; }

	private:
		int m_resultado;
		Fecha m_nuevaFechaSalida;
		wxDatePickerCtrl* m_datePicker;
	};
public:

	// Diálogo de login derivado del generado por wxFormBuilder (LoginDialog)
	class DialogLogin : public LoginDialog {
	public:
		DialogLogin(wxWindow* parent, Sesion& sesion);

		bool loginExitoso() const { return m_exitoso; }

	private:
		Sesion& m_sesion;
		bool m_exitoso;

		void OnIngresar(wxCommandEvent& event) override;
		void OnCancelar(wxCommandEvent& event) override;
	};

	private:

	// Diálogo de opciones derivado del generado por wxFormBuilder (MyDialog1)
	class DialogOpciones : public MyDialog1 {
	public:
		DialogOpciones(wxWindow* parent);

		void CargarOpciones(const std::vector<Propuesta>& opciones);
		size_t OpcionSeleccionada() const { return m_seleccionada; }

	private:
		size_t m_seleccionada;

		void OnSeleccionar1(wxCommandEvent& event) override;
		void OnSeleccionar2(wxCommandEvent& event) override;
		void OnSeleccionar3(wxCommandEvent& event) override;
	};
};

#endif
