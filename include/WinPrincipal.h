#ifndef WINPRINCIPAL_H
#define WINPRINCIPAL_H

#include <wx/frame.h>
#include <wx/notebook.h>
#include <wx/grid.h>
#include <wx/panel.h>
#include <wx/textctrl.h>
#include <wx/choice.h>
#include <wx/button.h>
#include <wx/stattext.h>
#include <wx/sizer.h>
#include <wx/checkbox.h>
#include <wx/msgdlg.h>

#include "GestorHotel.h"

class WinPrincipal : public wxFrame {
public:
	WinPrincipal(wxWindow *parent = NULL);
	~WinPrincipal();

private:
	// Datos
	GestorHotel m_gestor;

	// Controles
	wxNotebook* m_notebook;
	wxGrid* m_gridHabitaciones;
	wxTextCtrl* m_txtNumero;
	wxTextCtrl* m_txtPiso;
	wxTextCtrl* m_txtCapacidad;
	wxTextCtrl* m_txtPrecio;
	wxChoice* m_choiceTipo;
	wxCheckBox* m_chkDisponible;
	wxCheckBox* m_chkPremium;      // solo Suite
	wxTextCtrl* m_txtInteres;       // solo Suite

	// Métodos auxiliares
	void ConfigurarGridHabitaciones();
	void RefrescarGridHabitaciones();
	void LimpiarFormularioHabitacion();
	void OnTipoHabitacionChanged(wxCommandEvent& event);

	// Eventos
	void OnAgregarHabitacion(wxCommandEvent& event);
	void OnGuardar(wxCommandEvent& event);
	void OnCargar(wxCommandEvent& event);
	void OnSeleccionHabitacion(wxGridEvent& event);

	wxDECLARE_EVENT_TABLE();
};

#endif
