#include "WinPrincipal.h"
#include "HabitacionSuite.h"
#include "HabitacionCompartida.h"

#include <wx/valnum.h>

enum {
	ID_AGREGAR_HAB = wxID_HIGHEST + 1,
	ID_GUARDAR,
	ID_CARGAR,
	ID_CHOICE_TIPO
};

wxBEGIN_EVENT_TABLE(WinPrincipal, wxFrame)
	EVT_BUTTON(ID_AGREGAR_HAB, WinPrincipal::OnAgregarHabitacion)
	EVT_BUTTON(ID_GUARDAR, WinPrincipal::OnGuardar)
	EVT_BUTTON(ID_CARGAR, WinPrincipal::OnCargar)
	EVT_CHOICE(ID_CHOICE_TIPO, WinPrincipal::OnTipoHabitacionChanged)
	EVT_GRID_CELL_LEFT_CLICK(WinPrincipal::OnSeleccionHabitacion)
wxEND_EVENT_TABLE()

WinPrincipal::WinPrincipal(wxWindow *parent)
	: wxFrame(parent, wxID_ANY, "HotelManager - Prototipo", wxDefaultPosition, wxSize(950, 550)) {

	wxPanel* panelPrincipal = new wxPanel(this);
	wxBoxSizer* sizerPrincipal = new wxBoxSizer(wxVERTICAL);

	m_notebook = new wxNotebook(panelPrincipal, wxID_ANY);

	// ===================== TAB HABITACIONES =====================
	wxPanel* tabHabitaciones = new wxPanel(m_notebook);
	wxBoxSizer* sizerHab = new wxBoxSizer(wxHORIZONTAL);

	// Grilla izquierda
	m_gridHabitaciones = new wxGrid(tabHabitaciones, wxID_ANY);
	ConfigurarGridHabitaciones();
	sizerHab->Add(m_gridHabitaciones, 1, wxALL | wxEXPAND, 10);

	// Formulario derecha
	wxBoxSizer* sizerForm = new wxBoxSizer(wxVERTICAL);

	sizerForm->Add(new wxStaticText(tabHabitaciones, wxID_ANY, "Numero:"), 0, wxALL, 3);
	m_txtNumero = new wxTextCtrl(tabHabitaciones, wxID_ANY);
	sizerForm->Add(m_txtNumero, 0, wxALL | wxEXPAND, 3);

	sizerForm->Add(new wxStaticText(tabHabitaciones, wxID_ANY, "Piso:"), 0, wxALL, 3);
	m_txtPiso = new wxTextCtrl(tabHabitaciones, wxID_ANY);
	sizerForm->Add(m_txtPiso, 0, wxALL | wxEXPAND, 3);

	sizerForm->Add(new wxStaticText(tabHabitaciones, wxID_ANY, "Capacidad:"), 0, wxALL, 3);
	m_txtCapacidad = new wxTextCtrl(tabHabitaciones, wxID_ANY);
	sizerForm->Add(m_txtCapacidad, 0, wxALL | wxEXPAND, 3);

	sizerForm->Add(new wxStaticText(tabHabitaciones, wxID_ANY, "Precio base:"), 0, wxALL, 3);
	m_txtPrecio = new wxTextCtrl(tabHabitaciones, wxID_ANY);
	sizerForm->Add(m_txtPrecio, 0, wxALL | wxEXPAND, 3);

	sizerForm->Add(new wxStaticText(tabHabitaciones, wxID_ANY, "Tipo:"), 0, wxALL, 3);
	wxArrayString tipos;
	tipos.Add("Estandar");
	tipos.Add("Suite");
	tipos.Add("Compartida");
	m_choiceTipo = new wxChoice(tabHabitaciones, ID_CHOICE_TIPO, wxDefaultPosition, wxDefaultSize, tipos);
	m_choiceTipo->SetSelection(0);
	sizerForm->Add(m_choiceTipo, 0, wxALL | wxEXPAND, 3);

	m_chkDisponible = new wxCheckBox(tabHabitaciones, wxID_ANY, "Disponible");
	m_chkDisponible->SetValue(true);
	sizerForm->Add(m_chkDisponible, 0, wxALL, 3);

	m_chkPremium = new wxCheckBox(tabHabitaciones, wxID_ANY, "Servicio premium (Suite)");
	m_chkPremium->Enable(false);
	sizerForm->Add(m_chkPremium, 0, wxALL, 3);

	sizerForm->Add(new wxStaticText(tabHabitaciones, wxID_ANY, "Interes servicio % (Suite):"), 0, wxALL, 3);
	m_txtInteres = new wxTextCtrl(tabHabitaciones, wxID_ANY, "0");
	m_txtInteres->Enable(false);
	sizerForm->Add(m_txtInteres, 0, wxALL | wxEXPAND, 3);

	wxButton* btnAgregar = new wxButton(tabHabitaciones, ID_AGREGAR_HAB, "Agregar habitacion");
	sizerForm->Add(btnAgregar, 0, wxALL | wxEXPAND, 5);

	wxButton* btnGuardar = new wxButton(tabHabitaciones, ID_GUARDAR, "Guardar archivo");
	sizerForm->Add(btnGuardar, 0, wxALL | wxEXPAND, 5);

	wxButton* btnCargar = new wxButton(tabHabitaciones, ID_CARGAR, "Cargar archivo");
	sizerForm->Add(btnCargar, 0, wxALL | wxEXPAND, 5);

	sizerHab->Add(sizerForm, 0, wxALL | wxEXPAND, 10);
	tabHabitaciones->SetSizer(sizerHab);

	m_notebook->AddPage(tabHabitaciones, "Habitaciones");

	// Podés agregar más pestañas después (Huéspedes, Reservas, etc.)
	wxPanel* tabPendiente = new wxPanel(m_notebook);
	wxBoxSizer* sizerPendiente = new wxBoxSizer(wxVERTICAL);
	sizerPendiente->Add(new wxStaticText(tabPendiente, wxID_ANY,
		"Pestañas pendientes: Huespedes, Reservas, Estadisticas..."), 0, wxALL, 20);
	tabPendiente->SetSizer(sizerPendiente);
	m_notebook->AddPage(tabPendiente, "Pendiente");

	sizerPrincipal->Add(m_notebook, 1, wxEXPAND | wxALL, 5);
	panelPrincipal->SetSizer(sizerPrincipal);

	Centre();
}

WinPrincipal::~WinPrincipal() {}

void WinPrincipal::ConfigurarGridHabitaciones() {
	m_gridHabitaciones->CreateGrid(0, 6);
	m_gridHabitaciones->SetColLabelValue(0, "Nro");
	m_gridHabitaciones->SetColLabelValue(1, "Piso");
	m_gridHabitaciones->SetColLabelValue(2, "Tipo");
	m_gridHabitaciones->SetColLabelValue(3, "Capacidad");
	m_gridHabitaciones->SetColLabelValue(4, "Precio");
	m_gridHabitaciones->SetColLabelValue(5, "Disponible");
	m_gridHabitaciones->EnableEditing(false);
	m_gridHabitaciones->SetSelectionMode(wxGrid::wxGridSelectRows);
	m_gridHabitaciones->AutoSizeColumns();
}

void WinPrincipal::RefrescarGridHabitaciones() {
	const vector<Habitacion*>& habs = m_gestor.getHabitaciones();

	if (m_gridHabitaciones->GetNumberRows() > 0) {
		m_gridHabitaciones->DeleteRows(0, m_gridHabitaciones->GetNumberRows());
	}

	m_gridHabitaciones->AppendRows(habs.size());

	for (int i = 0; i < static_cast<int>(habs.size()); ++i) {
		Habitacion* h = habs[i];
		m_gridHabitaciones->SetCellValue(i, 0, wxString::Format("%u", h->getNumero()));
		m_gridHabitaciones->SetCellValue(i, 1, wxString::Format("%u", h->getPiso()));

		wxString tipo = "Estandar";
		if (h->Tipo() == TipoHabitacion::Suite) tipo = "Suite";
		else if (h->Tipo() == TipoHabitacion::Compartida) tipo = "Compartida";
		m_gridHabitaciones->SetCellValue(i, 2, tipo);

		m_gridHabitaciones->SetCellValue(i, 3, wxString::Format("%u", h->getCapacidad()));
		m_gridHabitaciones->SetCellValue(i, 4, wxString::Format("%.2f", h->getPrecio()));
		m_gridHabitaciones->SetCellValue(i, 5, h->getDisponibilidad() ? "Si" : "No");
	}

	m_gridHabitaciones->AutoSizeColumns();
}

void WinPrincipal::LimpiarFormularioHabitacion() {
	m_txtNumero->Clear();
	m_txtPiso->Clear();
	m_txtCapacidad->Clear();
	m_txtPrecio->Clear();
	m_choiceTipo->SetSelection(0);
	m_chkDisponible->SetValue(true);
	m_chkPremium->SetValue(false);
	m_txtInteres->SetValue("0");
	m_chkPremium->Enable(false);
	m_txtInteres->Enable(false);
}

void WinPrincipal::OnTipoHabitacionChanged(wxCommandEvent& event) {
	bool esSuite = (m_choiceTipo->GetSelection() == 1);
	m_chkPremium->Enable(esSuite);
	m_txtInteres->Enable(esSuite);
	event.Skip();
}

void WinPrincipal::OnAgregarHabitacion(wxCommandEvent& event) {
	long numero = 0, piso = 0, capacidad = 0;
	double precio = 0.0;

	if (!m_txtNumero->GetValue().ToLong(&numero) ||
		!m_txtPiso->GetValue().ToLong(&piso) ||
		!m_txtCapacidad->GetValue().ToLong(&capacidad) ||
		!m_txtPrecio->GetValue().ToDouble(&precio)) {
		wxMessageBox("Revisa los campos numericos.", "Error", wxOK | wxICON_ERROR);
		return;
	}

	if (numero <= 0 || capacidad <= 0 || precio < 0) {
		wxMessageBox("Numero/capacidad deben ser > 0 y precio >= 0.", "Error", wxOK | wxICON_ERROR);
		return;
	}

	if (m_gestor.BuscarHabitacion(static_cast<unsigned int>(numero)) != nullptr) {
		wxMessageBox("Ya existe una habitacion con ese numero.", "Error", wxOK | wxICON_ERROR);
		return;
	}

	bool disponible = m_chkDisponible->GetValue();
	int tipo = m_choiceTipo->GetSelection();
	Habitacion* nueva = nullptr;

	if (tipo == 0) {
		nueva = new Habitacion(numero, piso, capacidad, static_cast<float>(precio), disponible);
	} else if (tipo == 1) {
		double interes = 0.0;
		m_txtInteres->GetValue().ToDouble(&interes);
		nueva = new HabitacionSuite(numero, piso, capacidad, static_cast<float>(precio),
									disponible, m_chkPremium->GetValue(), static_cast<float>(interes));
	} else if (tipo == 2) {
		nueva = new HabitacionCompartida(numero, piso, capacidad, static_cast<float>(precio), disponible);
	}

	m_gestor.AgregarHabitacion(nueva);
	RefrescarGridHabitaciones();
	LimpiarFormularioHabitacion();
	wxMessageBox("Habitacion agregada correctamente.", "OK", wxOK | wxICON_INFORMATION);
}

void WinPrincipal::OnGuardar(wxCommandEvent& event) {
	m_gestor.GuardarEnArchivo();
	wxMessageBox("Datos guardados (habitaciones/huespedes/reservas).", "Guardar", wxOK | wxICON_INFORMATION);
}

void WinPrincipal::OnCargar(wxCommandEvent& event) {
	m_gestor.CargarDesdeArchivo();
	RefrescarGridHabitaciones();
	wxMessageBox("Datos cargados.", "Cargar", wxOK | wxICON_INFORMATION);
}

void WinPrincipal::OnSeleccionHabitacion(wxGridEvent& event) {
	int row = event.GetRow();
	if (row < 0) { event.Skip(); return; }

	m_txtNumero->SetValue(m_gridHabitaciones->GetCellValue(row, 0));
	m_txtPiso->SetValue(m_gridHabitaciones->GetCellValue(row, 1));

	wxString tipo = m_gridHabitaciones->GetCellValue(row, 2);
	if (tipo == "Estandar") m_choiceTipo->SetSelection(0);
	else if (tipo == "Suite") m_choiceTipo->SetSelection(1);
	else m_choiceTipo->SetSelection(2);

	m_txtCapacidad->SetValue(m_gridHabitaciones->GetCellValue(row, 3));
	m_txtPrecio->SetValue(m_gridHabitaciones->GetCellValue(row, 4));
	m_chkDisponible->SetValue(m_gridHabitaciones->GetCellValue(row, 5) == "Si");

	wxCommandEvent dummy;
	OnTipoHabitacionChanged(dummy);
	event.Skip();
}
