///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-115-g11c2dec8)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#pragma once

#include <wx/artprov.h>
#include <wx/xrc/xmlres.h>
#include <wx/string.h>
#include <wx/bitmap.h>
#include <wx/image.h>
#include <wx/icon.h>
#include <wx/menu.h>
#include <wx/gdicmn.h>
#include <wx/font.h>
#include <wx/colour.h>
#include <wx/settings.h>
#include <wx/grid.h>
#include <wx/stattext.h>
#include <wx/textctrl.h>
#include <wx/choice.h>
#include <wx/checkbox.h>
#include <wx/sizer.h>
#include <wx/button.h>
#include <wx/statbox.h>
#include <wx/datectrl.h>
#include <wx/dateevt.h>
#include <wx/panel.h>
#include <wx/combobox.h>
#include <wx/spinctrl.h>
#include <wx/notebook.h>
#include <wx/frame.h>
#include <wx/dialog.h>
#include <wx/statbmp.h>
#include <wx/scrolwin.h>

///////////////////////////////////////////////////////////////////////////

///////////////////////////////////////////////////////////////////////////////
/// Class winPrincipal
///////////////////////////////////////////////////////////////////////////////
class winPrincipal : public wxFrame
{
	private:

	protected:
		wxMenuBar* m_menubar1;
		wxMenu* menuArchivo;
		wxPanel* panelPrincipal;
		wxNotebook* m_notebook;
		wxPanel* tabHabitaciones;
		wxGrid* m_gridHabitaciones;
		wxStaticText* m_staticText2;
		wxTextCtrl* m_txtHabNumero;
		wxStaticText* m_staticText3;
		wxTextCtrl* m_txtHabPiso;
		wxStaticText* m_staticText4;
		wxTextCtrl* m_txtHabCapacidad;
		wxStaticText* m_staticText5;
		wxTextCtrl* m_txtHabPrecio;
		wxStaticText* m_staticText6;
		wxChoice* m_choiceHabTipo;
		wxStaticText* m_staticText9;
		wxCheckBox* m_chkHabDisponible;
		wxStaticText* m_staticText10;
		wxCheckBox* m_chkHabPremium;
		wxStaticText* m_staticText11;
		wxTextCtrl* m_txtHabInteres;
		wxButton* btnHabAgregar;
		wxButton* btnHabModificar;
		wxButton* btnHabEliminar;
		wxButton* btnHabLimpiar;
		wxStaticText* m_staticText12;
		wxTextCtrl* m_txtHabBuscarNro;
		wxButton* btnHabBuscar;
		wxStaticText* m_staticText13;
		wxChoice* m_choiceHabFiltroTipo;
		wxButton* btnHabFiltrar;
		wxButton* btnHabVerTodas;
		wxStaticText* m_staticTextHabRangoEntrada;
		wxDatePickerCtrl* m_dateHabFiltroDesde;
		wxStaticText* m_staticTextHabRangoSalida;
		wxDatePickerCtrl* m_dateHabFiltroHasta;
		wxButton* btnHabFiltrarRango;
		wxPanel* tabReservas;
		wxGrid* m_gridReservas;
		wxStaticText* m_staticTextRes1;
		wxChoice* m_choiceResHabitacion;
		wxStaticText* m_staticTextRes2;
		wxComboBox* m_txtResDni;
		wxStaticText* m_staticTextRes3;
		wxSpinCtrl* m_spinResCantidad;
		wxStaticText* m_staticTextRes4;
		wxDatePickerCtrl* m_dateResCheckIn;
		wxStaticText* m_staticTextRes5;
		wxDatePickerCtrl* m_dateResCheckOut;
		wxStaticText* m_staticTextRes6;
		wxStaticText* m_lblResTotal;
		wxButton* btnResCrear;
		wxStaticText* m_staticTextResSpacer1;
		wxButton* btnResOpciones;
		wxStaticText* m_staticTextResSpacer2;
		wxButton* btnResCalcular;
		wxButton* btnResCheckIn;
		wxButton* btnResEliminar;
		wxButton* btnResCheckOut;
		wxButton* btnResModificar;
		wxButton* btnResPagar;
		wxStaticText* m_staticTextResF1;
		wxTextCtrl* m_txtResBuscar;
		wxButton* btnResFiltrar;
		wxButton* btnResVerTodas;
		wxPanel* tabHuespedes;
		wxGrid* m_gridHuespedes;
		wxStaticText* m_staticText121;
		wxTextCtrl* m_txtHueDni;
		wxStaticText* m_staticText131;
		wxTextCtrl* m_txtHueNombre;
		wxStaticText* m_staticText14;
		wxTextCtrl* m_txtHueApellido;
		wxStaticText* m_staticText15;
		wxTextCtrl* m_txtHueCorreo;
		wxButton* btnHueAgregar;
		wxButton* btnHueModificar;
		wxButton* btnHueLimpiar;
		wxButton* btnHueEliminar;
		wxStaticText* m_staticText111;
		wxTextCtrl* m_txtHueBuscar;
		wxButton* btnHueBuscar;
		wxButton* btnHueVerTodos;
		wxPanel* tabEstadisticas;
		wxStaticText* m_staticTextEst1 ;
		wxChoice* m_choiceEstTipo;
		wxButton* btnEstCalcular;
		wxStaticText* m_staticTextEst2;
		wxStaticText* m_lblEstTotalHab;
		wxStaticText* m_staticTextEst3;
		wxStaticText* m_lblEstDisponibles;
		wxStaticText* m_staticTextEst4;
		wxStaticText* m_lblEstReservas;
		wxStaticText* m_staticTextEst5;
		wxStaticText* m_lblEstIngresos;
		wxStaticText* m_staticTextEst6;
		wxStaticText* m_lblEstEstadias;
		wxStaticText* m_staticTextEst7;
		wxStaticText* m_lblEstHospedados;
		wxStaticText* m_staticTextEst8;
		wxStaticText* m_lblEstCobrados;
		wxStaticText* m_staticTextEst9;
		wxStaticText* m_lblEstPendiente;
		wxStaticText* m_staticTextSimFecha;
		wxStaticText* m_lblSimFechaHora;
		wxStaticText* m_staticTextSimVel;
		wxChoice* m_choiceSimVelocidad;
		wxButton* btnSimPlay;
		wxButton* btnSimPausa;
		wxButton* btnEstComprobante;
		wxButton* btnEstExportarClientes;

		// Virtual event handlers, override them in your derived class
		virtual void OnGuardar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCargar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSalir( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSeleccionHabitacion( wxGridEvent& event ) { event.Skip(); }
		virtual void OnTipoHabitacionChanged( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnAgregarHabitacion( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnModificarHabitacion( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEliminarHabitacion( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnLimpiarHabitacion( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBuscarHabitacion( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnFiltrarHabitaciones( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnVerTodasHabitaciones( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSeleccionReserva( wxGridEvent& event ) { event.Skip(); }
		virtual void OnCrearReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnOpcionesReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCalcularTotalReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCheckIn( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEliminarReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCheckOut( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnModificarReserva( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnFiltrarReservas( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnVerTodasReservas( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSeleccionHuesped( wxGridEvent& event ) { event.Skip(); }
		virtual void OnAgregarHuesped( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnModificarHuesped( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnLimpiarHuesped( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnEliminarHuesped( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnBuscarHuesped( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnVerTodosHuespedes( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCalcularEstadisticas( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSimVelocidad( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSimPlay( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSimPausa( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnGenerarComprobante( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnExportarClientesExcel( wxCommandEvent& event ) { event.Skip(); }


	public:

		winPrincipal( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Hotel Manager"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 1357,630 ), long style = wxDEFAULT_FRAME_STYLE|wxTAB_TRAVERSAL );

		~winPrincipal();

};

///////////////////////////////////////////////////////////////////////////////
/// Class MyDialog1
///////////////////////////////////////////////////////////////////////////////
class MyDialog1 : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText33;
		wxStaticText* m_staticText34;
		wxStaticText* m_staticText41;
		wxStaticText* m_staticText42;
		wxStaticText* m_staticText43;
		wxStaticText* m_staticText44;
		wxStaticText* m_staticText45;
		wxStaticText* m_staticText46;
		wxStaticText* m_staticText47;
		wxStaticText* m_staticText35;
		wxStaticText* m_staticText36;
		wxStaticText* m_staticText37;
		wxStaticText* m_staticText38;
		wxStaticText* m_staticText39;
		wxStaticText* m_staticText40;
		wxButton* m_button23;
		wxStaticText* m_staticText341;
		wxStaticText* m_staticText411;
		wxStaticText* m_staticText421;
		wxStaticText* m_staticText431;
		wxStaticText* m_staticText441;
		wxStaticText* m_staticText451;
		wxStaticText* m_staticText461;
		wxStaticText* m_staticText471;
		wxStaticText* m_staticText351;
		wxStaticText* m_staticText361;
		wxStaticText* m_staticText371;
		wxStaticText* m_staticText381;
		wxStaticText* m_staticText391;
		wxStaticText* m_staticText401;
		wxButton* m_button231;
		wxStaticText* m_staticText342;
		wxStaticText* m_staticText412;
		wxStaticText* m_staticText422;
		wxStaticText* m_staticText432;
		wxStaticText* m_staticText442;
		wxStaticText* m_staticText452;
		wxStaticText* m_staticText462;
		wxStaticText* m_staticText472;
		wxStaticText* m_staticText352;
		wxStaticText* m_staticText362;
		wxStaticText* m_staticText372;
		wxStaticText* m_staticText382;
		wxStaticText* m_staticText392;
		wxStaticText* m_staticText402;
		wxButton* m_button232;

		// Virtual event handlers, override them in your derived class
		virtual void OnSeleccionar1( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSeleccionar2( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnSeleccionar3( wxCommandEvent& event ) { event.Skip(); }


	public:

		MyDialog1( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxEmptyString, const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 584,388 ), long style = wxDEFAULT_DIALOG_STYLE );

		~MyDialog1();

};

///////////////////////////////////////////////////////////////////////////////
/// Class LoginDialog
///////////////////////////////////////////////////////////////////////////////
class LoginDialog : public wxDialog
{
	private:

	protected:
		wxStaticBitmap* m_bitmap2;
		wxStaticText* m_staticTextLogin;
		wxStaticText* m_staticTextUsuario;
		wxTextCtrl* m_txtUsuario;
		wxStaticText* m_staticTextClave;
		wxTextCtrl* m_txtClave;
		wxButton* btnIngresar;
		wxButton* btnCancelar;

		// Virtual event handlers, override them in your derived class
		virtual void OnIngresar( wxCommandEvent& event ) { event.Skip(); }
		virtual void OnCancelar( wxCommandEvent& event ) { event.Skip(); }


	public:

		LoginDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Inicio de Sesión"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxSize( 631,200 ), long style = wxDEFAULT_DIALOG_STYLE );

		~LoginDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class CheckInDialog
///////////////////////////////////////////////////////////////////////////////
class CheckInDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticText81;
		wxScrolledWindow* m_scrolledWindow1;
		wxButton* m_button30;

	public:

		CheckInDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Check In - Registrar Llegada"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

		~CheckInDialog();

};

///////////////////////////////////////////////////////////////////////////////
/// Class PagoDialog
///////////////////////////////////////////////////////////////////////////////
class PagoDialog : public wxDialog
{
	private:

	protected:
		wxStaticText* m_staticTextPagoInfo;
		wxStaticText* m_staticTextPagoMonto;
		wxTextCtrl* m_txtPagoMonto;
		wxStaticText* m_staticTextPagoMetodo;
		wxChoice* m_choicePagoMetodo;
		wxButton* m_buttonPagoConfirmar;
		wxButton* m_buttonPagoCancelar;

	public:

		PagoDialog( wxWindow* parent, wxWindowID id = wxID_ANY, const wxString& title = wxT("Registrar Pago"), const wxPoint& pos = wxDefaultPosition, const wxSize& size = wxDefaultSize, long style = wxDEFAULT_DIALOG_STYLE|wxRESIZE_BORDER );

		~PagoDialog();

};

