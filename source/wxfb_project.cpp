///////////////////////////////////////////////////////////////////////////
// C++ code generated with wxFormBuilder (version 4.2.1-115-g11c2dec8)
// http://www.wxformbuilder.org/
//
// PLEASE DO *NOT* EDIT THIS FILE!
///////////////////////////////////////////////////////////////////////////

#include "wxfb_project.h"

///////////////////////////////////////////////////////////////////////////

winPrincipal::winPrincipal( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxFrame( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );
	this->SetBackgroundColour( wxSystemSettings::GetColour( wxSYS_COLOUR_BTNFACE ) );

	m_menubar1 = new wxMenuBar( 0 );
	menuArchivo = new wxMenu();
	wxMenuItem* menuGuardar;
	menuGuardar = new wxMenuItem( menuArchivo, wxID_ANY, wxString( wxT("Guardar") ) , wxEmptyString, wxITEM_NORMAL );
	menuArchivo->Append( menuGuardar );

	wxMenuItem* menuCargar;
	menuCargar = new wxMenuItem( menuArchivo, wxID_ANY, wxString( wxT("Cargar") ) , wxEmptyString, wxITEM_NORMAL );
	menuArchivo->Append( menuCargar );

	wxMenuItem* menuSalir;
	menuSalir = new wxMenuItem( menuArchivo, wxID_ANY, wxString( wxT("Salir") ) , wxEmptyString, wxITEM_NORMAL );
	menuArchivo->Append( menuSalir );

	m_menubar1->Append( menuArchivo, wxT("Archivo") );

	this->SetMenuBar( m_menubar1 );

	wxBoxSizer* sizerPrincipal;
	sizerPrincipal = new wxBoxSizer( wxVERTICAL );

	panelPrincipal = new wxPanel( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* sizerPanelPrincipal;
	sizerPanelPrincipal = new wxBoxSizer( wxVERTICAL );

	m_notebook = new wxNotebook( panelPrincipal, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );
	tabHabitaciones = new wxPanel( m_notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* sizerHabMain;
	sizerHabMain = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* sizerHabTop;
	sizerHabTop = new wxBoxSizer( wxHORIZONTAL );

	m_gridHabitaciones = new wxGrid( tabHabitaciones, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_gridHabitaciones->CreateGrid( 0, 6 );
	m_gridHabitaciones->EnableEditing( true );
	m_gridHabitaciones->EnableGridLines( true );
	m_gridHabitaciones->EnableDragGridSize( false );
	m_gridHabitaciones->SetMargins( 0, 0 );

	// Columns
	m_gridHabitaciones->EnableDragColMove( false );
	m_gridHabitaciones->EnableDragColSize( true );
	m_gridHabitaciones->SetColLabelValue( 0, wxT("Nro") );
	m_gridHabitaciones->SetColLabelValue( 1, wxT("Piso") );
	m_gridHabitaciones->SetColLabelValue( 2, wxT("Tipo") );
	m_gridHabitaciones->SetColLabelValue( 3, wxT("Capacidad") );
	m_gridHabitaciones->SetColLabelValue( 4, wxT("Precio") );
	m_gridHabitaciones->SetColLabelValue( 5, wxT("Disponible") );
	m_gridHabitaciones->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_gridHabitaciones->EnableDragRowSize( true );
	m_gridHabitaciones->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_gridHabitaciones->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	sizerHabTop->Add( m_gridHabitaciones, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerHabForm;
	sbSizerHabForm = new wxStaticBoxSizer( wxVERTICAL, tabHabitaciones, wxT("Datos de habitación") );

	wxFlexGridSizer* fgSizerHab;
	fgSizerHab = new wxFlexGridSizer( 0, 2, 5, 5 );
	fgSizerHab->AddGrowableCol( 1 );
	fgSizerHab->SetFlexibleDirection( wxBOTH );
	fgSizerHab->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticText2 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Número:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText2->Wrap( -1 );
	fgSizerHab->Add( m_staticText2, 0, wxALL, 5 );

	m_txtHabNumero = new wxTextCtrl( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizerHab->Add( m_txtHabNumero, 0, wxALL, 5 );

	m_staticText3 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Piso:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText3->Wrap( -1 );
	fgSizerHab->Add( m_staticText3, 0, wxALL, 5 );

	m_txtHabPiso = new wxTextCtrl( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizerHab->Add( m_txtHabPiso, 0, wxALL, 5 );

	m_staticText4 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Capacidad:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText4->Wrap( -1 );
	fgSizerHab->Add( m_staticText4, 0, wxALL, 5 );

	m_txtHabCapacidad = new wxTextCtrl( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizerHab->Add( m_txtHabCapacidad, 0, wxALL, 5 );

	m_staticText5 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Precio base:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText5->Wrap( -1 );
	fgSizerHab->Add( m_staticText5, 0, wxALL, 5 );

	m_txtHabPrecio = new wxTextCtrl( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizerHab->Add( m_txtHabPrecio, 0, wxALL, 5 );

	m_staticText6 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Tipo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText6->Wrap( -1 );
	fgSizerHab->Add( m_staticText6, 0, wxALL, 5 );

	wxString m_choiceHabTipoChoices[] = { wxT("Estandar"), wxT("Suite"), wxT("Compartida") };
	int m_choiceHabTipoNChoices = sizeof( m_choiceHabTipoChoices ) / sizeof( wxString );
	m_choiceHabTipo = new wxChoice( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceHabTipoNChoices, m_choiceHabTipoChoices, 0 );
	m_choiceHabTipo->SetSelection( 0 );
	fgSizerHab->Add( m_choiceHabTipo, 0, wxALL, 5 );

	m_staticText9 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Habilitada:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText9->Wrap( -1 );
	fgSizerHab->Add( m_staticText9, 0, wxALL, 5 );

	m_chkHabDisponible = new wxCheckBox( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Sí"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizerHab->Add( m_chkHabDisponible, 0, wxALL, 5 );

	m_staticText10 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Premium (Suite):"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText10->Wrap( -1 );
	fgSizerHab->Add( m_staticText10, 0, wxALL, 5 );

	m_chkHabPremium = new wxCheckBox( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Servicio premium"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizerHab->Add( m_chkHabPremium, 0, wxALL, 5 );

	m_staticText11 = new wxStaticText( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Interés % (Suite):"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText11->Wrap( -1 );
	fgSizerHab->Add( m_staticText11, 0, wxALL, 5 );

	m_txtHabInteres = new wxTextCtrl( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("0"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizerHab->Add( m_txtHabInteres, 0, wxALL, 5 );


	sbSizerHabForm->Add( fgSizerHab, 1, wxEXPAND, 5 );

	wxBoxSizer* sizerHabBtns;
	sizerHabBtns = new wxBoxSizer( wxHORIZONTAL );

	btnHabAgregar = new wxButton( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Agregar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHabBtns->Add( btnHabAgregar, 0, wxALL, 5 );

	btnHabModificar = new wxButton( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Modificar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHabBtns->Add( btnHabModificar, 0, wxALL, 5 );

	btnHabEliminar = new wxButton( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHabBtns->Add( btnHabEliminar, 0, wxALL, 5 );

	btnHabLimpiar = new wxButton( sbSizerHabForm->GetStaticBox(), wxID_ANY, wxT("Limpiar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHabBtns->Add( btnHabLimpiar, 0, wxALL, 5 );


	sbSizerHabForm->Add( sizerHabBtns, 0, wxEXPAND, 5 );


	sizerHabTop->Add( sbSizerHabForm, 1, wxEXPAND, 5 );


	sizerHabMain->Add( sizerHabTop, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerHabFiltro;
	sbSizerHabFiltro = new wxStaticBoxSizer( wxHORIZONTAL, tabHabitaciones, wxT("Búsqueda / filtro") );

	m_staticText12 = new wxStaticText( sbSizerHabFiltro->GetStaticBox(), wxID_ANY, wxT("Buscar nro:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText12->Wrap( -1 );
	sbSizerHabFiltro->Add( m_staticText12, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_txtHabBuscarNro = new wxTextCtrl( sbSizerHabFiltro->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHabFiltro->Add( m_txtHabBuscarNro, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnHabBuscar = new wxButton( sbSizerHabFiltro->GetStaticBox(), wxID_ANY, wxT("Buscar"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHabFiltro->Add( btnHabBuscar, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_staticText13 = new wxStaticText( sbSizerHabFiltro->GetStaticBox(), wxID_ANY, wxT("Tipo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText13->Wrap( -1 );
	sbSizerHabFiltro->Add( m_staticText13, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	wxString m_choiceHabFiltroTipoChoices[] = { wxT("Todas"), wxT("Estandar"), wxT("Suite"), wxT("Compartida") };
	int m_choiceHabFiltroTipoNChoices = sizeof( m_choiceHabFiltroTipoChoices ) / sizeof( wxString );
	m_choiceHabFiltroTipo = new wxChoice( sbSizerHabFiltro->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceHabFiltroTipoNChoices, m_choiceHabFiltroTipoChoices, 0 );
	m_choiceHabFiltroTipo->SetSelection( 0 );
	sbSizerHabFiltro->Add( m_choiceHabFiltroTipo, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnHabFiltrar = new wxButton( sbSizerHabFiltro->GetStaticBox(), wxID_ANY, wxT("Filtrar"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHabFiltro->Add( btnHabFiltrar, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnHabVerTodas = new wxButton( sbSizerHabFiltro->GetStaticBox(), wxID_ANY, wxT("Ver todas"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHabFiltro->Add( btnHabVerTodas, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	sizerHabMain->Add( sbSizerHabFiltro, 0, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerHabRango;
	sbSizerHabRango = new wxStaticBoxSizer( wxHORIZONTAL, tabHabitaciones, wxT("Disponibilidad por rango") );

	m_staticTextHabRangoEntrada = new wxStaticText( sbSizerHabRango->GetStaticBox(), wxID_ANY, wxT("Entrada:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextHabRangoEntrada->Wrap( -1 );
	sbSizerHabRango->Add( m_staticTextHabRangoEntrada, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_dateHabFiltroDesde = new wxDatePickerCtrl( sbSizerHabRango->GetStaticBox(), wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT );
	sbSizerHabRango->Add( m_dateHabFiltroDesde, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_staticTextHabRangoSalida = new wxStaticText( sbSizerHabRango->GetStaticBox(), wxID_ANY, wxT("Salida:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextHabRangoSalida->Wrap( -1 );
	sbSizerHabRango->Add( m_staticTextHabRangoSalida, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_dateHabFiltroHasta = new wxDatePickerCtrl( sbSizerHabRango->GetStaticBox(), wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT );
	sbSizerHabRango->Add( m_dateHabFiltroHasta, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnHabFiltrarRango = new wxButton( sbSizerHabRango->GetStaticBox(), wxID_ANY, wxT("Filtrar rango"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHabRango->Add( btnHabFiltrarRango, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	sizerHabMain->Add( sbSizerHabRango, 0, wxEXPAND, 5 );


	tabHabitaciones->SetSizer( sizerHabMain );
	tabHabitaciones->Layout();
	sizerHabMain->Fit( tabHabitaciones );
	m_notebook->AddPage( tabHabitaciones, wxT("Habitaciones"), false );
	tabReservas = new wxPanel( m_notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* sizerResMain;
	sizerResMain = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* sizerResTop;
	sizerResTop = new wxBoxSizer( wxHORIZONTAL );

	m_gridReservas = new wxGrid( tabReservas, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_gridReservas->CreateGrid( 0, 8 );
	m_gridReservas->EnableEditing( false );
	m_gridReservas->EnableGridLines( true );
	m_gridReservas->EnableDragGridSize( false );
	m_gridReservas->SetMargins( 0, 0 );

	// Columns
	m_gridReservas->SetColSize( 0, 80 );
	m_gridReservas->SetColSize( 1, 73 );
	m_gridReservas->SetColSize( 2, 80 );
	m_gridReservas->SetColSize( 3, 80 );
	m_gridReservas->SetColSize( 4, 80 );
	m_gridReservas->SetColSize( 5, 80 );
	m_gridReservas->SetColSize( 6, 80 );
	m_gridReservas->SetColSize( 7, 80 );
	m_gridReservas->EnableDragColMove( false );
	m_gridReservas->EnableDragColSize( true );
	m_gridReservas->SetColLabelValue( 0, wxT("Nro Hab") );
	m_gridReservas->SetColLabelValue( 1, wxT("DNI Responsable") );
	m_gridReservas->SetColLabelValue( 2, wxT("Cant. Huespedes") );
	m_gridReservas->SetColLabelValue( 3, wxT("Check-in") );
	m_gridReservas->SetColLabelValue( 4, wxT("Check-out") );
	m_gridReservas->SetColLabelValue( 5, wxT("Noches") );
	m_gridReservas->SetColLabelValue( 6, wxT("Total") );
	m_gridReservas->SetColLabelValue( 7, wxT("Estado") );
	m_gridReservas->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_gridReservas->EnableDragRowSize( true );
	m_gridReservas->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_gridReservas->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	sizerResTop->Add( m_gridReservas, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerResForm;
	sbSizerResForm = new wxStaticBoxSizer( wxVERTICAL, tabReservas, wxT("Datos") );

	wxFlexGridSizer* fgSizerRes;
	fgSizerRes = new wxFlexGridSizer( 0, 2, 5, 5 );
	fgSizerRes->AddGrowableCol( 1 );
	fgSizerRes->SetFlexibleDirection( wxBOTH );
	fgSizerRes->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticTextRes1 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Habitación:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextRes1->Wrap( -1 );
	fgSizerRes->Add( m_staticTextRes1, 0, wxALL, 5 );

	wxArrayString m_choiceResHabitacionChoices;
	m_choiceResHabitacion = new wxChoice( sbSizerResForm->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceResHabitacionChoices, 0 );
	m_choiceResHabitacion->SetSelection( 0 );
	fgSizerRes->Add( m_choiceResHabitacion, 0, wxALL|wxEXPAND, 5 );

	m_staticTextRes2 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("DNI responsable:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextRes2->Wrap( -1 );
	fgSizerRes->Add( m_staticTextRes2, 0, wxALL, 5 );

	m_txtResDni = new wxComboBox( sbSizerResForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0, NULL, wxCB_DROPDOWN );
	fgSizerRes->Add( m_txtResDni, 0, wxALL|wxEXPAND, 5 );

	m_staticTextRes3 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Cantidad huéspedes:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextRes3->Wrap( -1 );
	fgSizerRes->Add( m_staticTextRes3, 0, wxALL, 5 );

	m_spinResCantidad = new wxSpinCtrl( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("1"), wxDefaultPosition, wxDefaultSize, wxSP_ARROW_KEYS, 1, 20, 0 );
	fgSizerRes->Add( m_spinResCantidad, 0, wxALL|wxEXPAND, 5 );

	m_staticTextRes4 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Check-in:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextRes4->Wrap( -1 );
	fgSizerRes->Add( m_staticTextRes4, 0, wxALL, 5 );

	m_dateResCheckIn = new wxDatePickerCtrl( sbSizerResForm->GetStaticBox(), wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT );
	fgSizerRes->Add( m_dateResCheckIn, 0, wxALL|wxEXPAND, 5 );

	m_staticTextRes5 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Check-out:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextRes5->Wrap( -1 );
	fgSizerRes->Add( m_staticTextRes5, 0, wxALL, 5 );

	m_dateResCheckOut = new wxDatePickerCtrl( sbSizerResForm->GetStaticBox(), wxID_ANY, wxDefaultDateTime, wxDefaultPosition, wxDefaultSize, wxDP_DEFAULT );
	fgSizerRes->Add( m_dateResCheckOut, 0, wxALL|wxEXPAND, 5 );

	m_staticTextRes6 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Total estimado:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextRes6->Wrap( -1 );
	fgSizerRes->Add( m_staticTextRes6, 0, wxALL, 5 );

	m_lblResTotal = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("$0.00"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblResTotal->Wrap( -1 );
	fgSizerRes->Add( m_lblResTotal, 0, wxALL, 5 );


	sbSizerResForm->Add( fgSizerRes, 1, wxEXPAND, 5 );

	wxFlexGridSizer* fgSizer9;
	fgSizer9 = new wxFlexGridSizer( 5, 2, 5, 5 );
	fgSizer9->AddGrowableCol( 0 );
	fgSizer9->AddGrowableCol( 1 );
	fgSizer9->SetFlexibleDirection( wxBOTH );
	fgSizer9->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	btnResCrear = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Crear"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResCrear, 0, wxEXPAND|wxALL, 5 );

	m_staticTextResSpacer1 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextResSpacer1->Wrap( -1 );
	fgSizer9->Add( m_staticTextResSpacer1, 0, wxEXPAND|wxALL, 5 );

	btnResOpciones = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Opciones"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResOpciones, 0, wxEXPAND|wxALL, 5 );

	m_staticTextResSpacer2 = new wxStaticText( sbSizerResForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextResSpacer2->Wrap( -1 );
	fgSizer9->Add( m_staticTextResSpacer2, 0, wxEXPAND|wxALL, 5 );

	btnResCalcular = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Calcular"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResCalcular, 0, wxEXPAND|wxALL, 5 );

	btnResCheckIn = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Check In"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResCheckIn, 0, wxEXPAND|wxALL, 5 );

	btnResEliminar = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResEliminar, 0, wxEXPAND|wxALL, 5 );

	btnResCheckOut = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Check Out"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResCheckOut, 0, wxEXPAND|wxALL, 5 );

	btnResModificar = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Modificar"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResModificar, 0, wxEXPAND|wxALL, 5 );

	btnResPagar = new wxButton( sbSizerResForm->GetStaticBox(), wxID_ANY, wxT("Pagar"), wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer9->Add( btnResPagar, 0, wxEXPAND|wxALL, 5 );


	sbSizerResForm->Add( fgSizer9, 0, wxEXPAND, 5 );


	sizerResTop->Add( sbSizerResForm, 1, wxEXPAND, 5 );


	sizerResMain->Add( sizerResTop, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerResFiltro;
	sbSizerResFiltro = new wxStaticBoxSizer( wxHORIZONTAL, tabReservas, wxT("Filtros") );

	m_staticTextResF1 = new wxStaticText( sbSizerResFiltro->GetStaticBox(), wxID_ANY, wxT("DNI/Nro hab:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextResF1->Wrap( -1 );
	sbSizerResFiltro->Add( m_staticTextResF1, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_txtResBuscar = new wxTextCtrl( sbSizerResFiltro->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerResFiltro->Add( m_txtResBuscar, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnResFiltrar = new wxButton( sbSizerResFiltro->GetStaticBox(), wxID_ANY, wxT("Filtrar"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerResFiltro->Add( btnResFiltrar, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnResVerTodas = new wxButton( sbSizerResFiltro->GetStaticBox(), wxID_ANY, wxT("Ver todas"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerResFiltro->Add( btnResVerTodas, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	sizerResMain->Add( sbSizerResFiltro, 0, wxEXPAND, 5 );


	tabReservas->SetSizer( sizerResMain );
	tabReservas->Layout();
	sizerResMain->Fit( tabReservas );
	m_notebook->AddPage( tabReservas, wxT("Hospedaje - Reservas"), true );
	tabHuespedes = new wxPanel( m_notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* sizerHueMain;
	sizerHueMain = new wxBoxSizer( wxVERTICAL );

	wxBoxSizer* sizerHueTop;
	sizerHueTop = new wxBoxSizer( wxHORIZONTAL );

	m_gridHuespedes = new wxGrid( tabHuespedes, wxID_ANY, wxDefaultPosition, wxDefaultSize, 0 );

	// Grid
	m_gridHuespedes->CreateGrid( 0, 6 );
	m_gridHuespedes->EnableEditing( true );
	m_gridHuespedes->EnableGridLines( true );
	m_gridHuespedes->EnableDragGridSize( false );
	m_gridHuespedes->SetMargins( 0, 0 );

	// Columns
	m_gridHuespedes->EnableDragColMove( false );
	m_gridHuespedes->EnableDragColSize( true );
	m_gridHuespedes->SetColLabelValue( 0, wxT("DNI") );
	m_gridHuespedes->SetColLabelValue( 1, wxT("Nombre") );
	m_gridHuespedes->SetColLabelValue( 2, wxT("Apellido") );
	m_gridHuespedes->SetColLabelValue( 3, wxT("Correo") );
	m_gridHuespedes->SetColLabelValue( 4, wxT("Reservas") );
	m_gridHuespedes->SetColLabelValue( 5, wxT("Estadías") );
	m_gridHuespedes->SetColLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Rows
	m_gridHuespedes->EnableDragRowSize( true );
	m_gridHuespedes->SetRowLabelAlignment( wxALIGN_CENTER, wxALIGN_CENTER );

	// Label Appearance

	// Cell Defaults
	m_gridHuespedes->SetDefaultCellAlignment( wxALIGN_LEFT, wxALIGN_TOP );
	sizerHueTop->Add( m_gridHuespedes, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerHueForm;
	sbSizerHueForm = new wxStaticBoxSizer( wxVERTICAL, tabHuespedes, wxT("Datos del cliente") );

	wxFlexGridSizer* fgSizer2;
	fgSizer2 = new wxFlexGridSizer( 0, 2, 5, 5 );
	fgSizer2->AddGrowableCol( 1 );
	fgSizer2->SetFlexibleDirection( wxBOTH );
	fgSizer2->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticText121 = new wxStaticText( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("DNI:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText121->Wrap( -1 );
	fgSizer2->Add( m_staticText121, 0, wxALL, 5 );

	m_txtHueDni = new wxTextCtrl( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer2->Add( m_txtHueDni, 0, wxALL, 5 );

	m_staticText131 = new wxStaticText( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("Nombre:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText131->Wrap( -1 );
	fgSizer2->Add( m_staticText131, 0, wxALL, 5 );

	m_txtHueNombre = new wxTextCtrl( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer2->Add( m_txtHueNombre, 0, wxALL, 5 );

	m_staticText14 = new wxStaticText( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("Apellido:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText14->Wrap( -1 );
	fgSizer2->Add( m_staticText14, 0, wxALL, 5 );

	m_txtHueApellido = new wxTextCtrl( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer2->Add( m_txtHueApellido, 0, wxALL, 5 );

	m_staticText15 = new wxStaticText( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("Correo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText15->Wrap( -1 );
	fgSizer2->Add( m_staticText15, 0, wxALL, 5 );

	m_txtHueCorreo = new wxTextCtrl( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	fgSizer2->Add( m_txtHueCorreo, 0, wxALL, 5 );


	sbSizerHueForm->Add( fgSizer2, 1, wxEXPAND, 5 );

	wxBoxSizer* sizerHueBtns;
	sizerHueBtns = new wxBoxSizer( wxHORIZONTAL );

	btnHueAgregar = new wxButton( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("Agregar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHueBtns->Add( btnHueAgregar, 0, wxALL, 5 );

	btnHueModificar = new wxButton( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("Modificar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHueBtns->Add( btnHueModificar, 0, wxALL, 5 );

	btnHueLimpiar = new wxButton( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("Limpiar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHueBtns->Add( btnHueLimpiar, 0, wxALL, 5 );

	btnHueEliminar = new wxButton( sbSizerHueForm->GetStaticBox(), wxID_ANY, wxT("Eliminar"), wxDefaultPosition, wxDefaultSize, 0 );
	sizerHueBtns->Add( btnHueEliminar, 0, wxALL, 5 );


	sbSizerHueForm->Add( sizerHueBtns, 0, wxEXPAND, 5 );


	sizerHueTop->Add( sbSizerHueForm, 1, wxEXPAND, 5 );


	sizerHueMain->Add( sizerHueTop, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerHueFiltro;
	sbSizerHueFiltro = new wxStaticBoxSizer( wxHORIZONTAL, tabHuespedes, wxT("Búsqueda") );

	m_staticText111 = new wxStaticText( sbSizerHueFiltro->GetStaticBox(), wxID_ANY, wxT("DNI:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText111->Wrap( -1 );
	sbSizerHueFiltro->Add( m_staticText111, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_txtHueBuscar = new wxTextCtrl( sbSizerHueFiltro->GetStaticBox(), wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHueFiltro->Add( m_txtHueBuscar, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnHueBuscar = new wxButton( sbSizerHueFiltro->GetStaticBox(), wxID_ANY, wxT("Buscar"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHueFiltro->Add( btnHueBuscar, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	btnHueVerTodos = new wxButton( sbSizerHueFiltro->GetStaticBox(), wxID_ANY, wxT("Ver todos"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerHueFiltro->Add( btnHueVerTodos, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	sizerHueMain->Add( sbSizerHueFiltro, 0, wxEXPAND, 5 );


	tabHuespedes->SetSizer( sizerHueMain );
	tabHuespedes->Layout();
	sizerHueMain->Fit( tabHuespedes );
	m_notebook->AddPage( tabHuespedes, wxT("Clientes"), false );
	tabEstadisticas = new wxPanel( m_notebook, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxTAB_TRAVERSAL );
	wxBoxSizer* sizerEstMain;
	sizerEstMain = new wxBoxSizer( wxVERTICAL );

	wxStaticBoxSizer* sbSizerEstFiltros;
	sbSizerEstFiltros = new wxStaticBoxSizer( wxHORIZONTAL, tabEstadisticas, wxT("Filtros") );

	m_staticTextEst1  = new wxStaticText( sbSizerEstFiltros->GetStaticBox(), wxID_ANY, wxT("Tipo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst1 ->Wrap( -1 );
	sbSizerEstFiltros->Add( m_staticTextEst1 , 0, wxALL, 5 );

	wxString m_choiceEstTipoChoices[] = { wxT("Todas"), wxT("Estandar"), wxT("Suite"), wxT("Compartida") };
	int m_choiceEstTipoNChoices = sizeof( m_choiceEstTipoChoices ) / sizeof( wxString );
	m_choiceEstTipo = new wxChoice( sbSizerEstFiltros->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceEstTipoNChoices, m_choiceEstTipoChoices, 0 );
	m_choiceEstTipo->SetSelection( 0 );
	sbSizerEstFiltros->Add( m_choiceEstTipo, 0, wxALL, 5 );

	btnEstCalcular = new wxButton( sbSizerEstFiltros->GetStaticBox(), wxID_ANY, wxT("Calcular"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerEstFiltros->Add( btnEstCalcular, 0, wxALL, 5 );


	sizerEstMain->Add( sbSizerEstFiltros, 0, wxALL|wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerEstResumen;
	sbSizerEstResumen = new wxStaticBoxSizer( wxVERTICAL, tabEstadisticas, wxT("Resumen") );

	wxFlexGridSizer* fgSizerEst;
	fgSizerEst = new wxFlexGridSizer( 0, 2, 5, 5 );
	fgSizerEst->AddGrowableCol( 1 );
	fgSizerEst->SetFlexibleDirection( wxBOTH );
	fgSizerEst->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticTextEst2 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Total habitaciones:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst2->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst2, 0, wxALL, 5 );

	m_lblEstTotalHab = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("0"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstTotalHab->Wrap( -1 );
	fgSizerEst->Add( m_lblEstTotalHab, 0, wxALL, 5 );

	m_staticTextEst3 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Disponibles:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst3->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst3, 0, wxALL, 5 );

	m_lblEstDisponibles = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("0"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstDisponibles->Wrap( -1 );
	fgSizerEst->Add( m_lblEstDisponibles, 0, wxALL, 5 );

	m_staticTextEst4 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Reservas cargadas:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst4->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst4, 0, wxALL, 5 );

	m_lblEstReservas = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("0"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstReservas->Wrap( -1 );
	fgSizerEst->Add( m_lblEstReservas, 0, wxALL, 5 );

	m_staticTextEst5 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Ingresos estimados:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst5->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst5, 0, wxALL, 5 );

	m_lblEstIngresos = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("$0.00"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstIngresos->Wrap( -1 );
	fgSizerEst->Add( m_lblEstIngresos, 0, wxALL, 5 );

	m_staticTextEst6 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Estadias activas:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst6->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst6, 0, wxALL, 5 );

	m_lblEstEstadias = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("0"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstEstadias->Wrap( -1 );
	fgSizerEst->Add( m_lblEstEstadias, 0, wxALL, 5 );

	m_staticTextEst7 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Huespedes hospedados:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst7->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst7, 0, wxALL, 5 );

	m_lblEstHospedados = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("0"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstHospedados->Wrap( -1 );
	fgSizerEst->Add( m_lblEstHospedados, 0, wxALL, 5 );

	m_staticTextEst8 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Ingresos cobrados:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst8->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst8, 0, wxALL, 5 );

	m_lblEstCobrados = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("$0.00"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstCobrados->Wrap( -1 );
	fgSizerEst->Add( m_lblEstCobrados, 0, wxALL, 5 );

	m_staticTextEst9 = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("Saldo pendiente:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextEst9->Wrap( -1 );
	fgSizerEst->Add( m_staticTextEst9, 0, wxALL, 5 );

	m_lblEstPendiente = new wxStaticText( sbSizerEstResumen->GetStaticBox(), wxID_ANY, wxT("$0.00"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblEstPendiente->Wrap( -1 );
	fgSizerEst->Add( m_lblEstPendiente, 0, wxALL, 5 );


	sbSizerEstResumen->Add( fgSizerEst, 1, wxEXPAND, 5 );


	sizerEstMain->Add( sbSizerEstResumen, 0, wxALL|wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerEstSim;
	sbSizerEstSim = new wxStaticBoxSizer( wxVERTICAL, tabEstadisticas, wxT("Simulador de Tiempo") );

	wxBoxSizer* bSizerSimFecha;
	bSizerSimFecha = new wxBoxSizer( wxHORIZONTAL );

	m_staticTextSimFecha = new wxStaticText( sbSizerEstSim->GetStaticBox(), wxID_ANY, wxT("Fecha/Hora simulada:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextSimFecha->Wrap( -1 );
	bSizerSimFecha->Add( m_staticTextSimFecha, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_lblSimFechaHora = new wxStaticText( sbSizerEstSim->GetStaticBox(), wxID_ANY, wxT("--/--/---- --:--"), wxDefaultPosition, wxDefaultSize, 0 );
	m_lblSimFechaHora->Wrap( -1 );
	bSizerSimFecha->Add( m_lblSimFechaHora, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	sbSizerEstSim->Add( bSizerSimFecha, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizerSimVel;
	bSizerSimVel = new wxBoxSizer( wxHORIZONTAL );

	m_staticTextSimVel = new wxStaticText( sbSizerEstSim->GetStaticBox(), wxID_ANY, wxT("Velocidad:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextSimVel->Wrap( -1 );
	bSizerSimVel->Add( m_staticTextSimVel, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	wxString m_choiceSimVelocidadChoices[] = { wxT("1x (tiempo real)"), wxT("6x"), wxT("60x (1 min/seg)"), wxT("3600x (1h/seg)") };
	int m_choiceSimVelocidadNChoices = sizeof( m_choiceSimVelocidadChoices ) / sizeof( wxString );
	m_choiceSimVelocidad = new wxChoice( sbSizerEstSim->GetStaticBox(), wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choiceSimVelocidadNChoices, m_choiceSimVelocidadChoices, 0 );
	m_choiceSimVelocidad->SetSelection( 0 );
	bSizerSimVel->Add( m_choiceSimVelocidad, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );


	sbSizerEstSim->Add( bSizerSimVel, 0, wxEXPAND, 5 );

	wxBoxSizer* bSizerSimBtns;
	bSizerSimBtns = new wxBoxSizer( wxHORIZONTAL );

	btnSimPlay = new wxButton( sbSizerEstSim->GetStaticBox(), wxID_ANY, wxT("Play"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerSimBtns->Add( btnSimPlay, 0, wxALL, 5 );

	btnSimPausa = new wxButton( sbSizerEstSim->GetStaticBox(), wxID_ANY, wxT("Pausa"), wxDefaultPosition, wxDefaultSize, 0 );
	btnSimPausa->Enable( false );

	bSizerSimBtns->Add( btnSimPausa, 0, wxALL, 5 );


	sbSizerEstSim->Add( bSizerSimBtns, 0, wxALIGN_CENTER_HORIZONTAL|wxALL, 5 );


	sizerEstMain->Add( sbSizerEstSim, 0, wxALL|wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerEstReporte;
	sbSizerEstReporte = new wxStaticBoxSizer( wxHORIZONTAL, tabEstadisticas, wxT("Reporte") );

	btnEstComprobante = new wxButton( sbSizerEstReporte->GetStaticBox(), wxID_ANY, wxT("Generar comprobante TXT"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerEstReporte->Add( btnEstComprobante, 0, wxALL, 5 );

	btnEstExportarClientes = new wxButton( sbSizerEstReporte->GetStaticBox(), wxID_ANY, wxT("Exportar clientes (XLS)"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizerEstReporte->Add( btnEstExportarClientes, 0, wxALL, 5 );


	sizerEstMain->Add( sbSizerEstReporte, 1, wxALL|wxEXPAND, 5 );


	tabEstadisticas->SetSizer( sizerEstMain );
	tabEstadisticas->Layout();
	sizerEstMain->Fit( tabEstadisticas );
	m_notebook->AddPage( tabEstadisticas, wxT("Estadisticas"), false );

	sizerPanelPrincipal->Add( m_notebook, 1, wxEXPAND | wxALL, 5 );


	panelPrincipal->SetSizer( sizerPanelPrincipal );
	panelPrincipal->Layout();
	sizerPanelPrincipal->Fit( panelPrincipal );
	sizerPrincipal->Add( panelPrincipal, 1, wxEXPAND | wxALL, 5 );


	this->SetSizer( sizerPrincipal );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	menuArchivo->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( winPrincipal::OnGuardar ), this, menuGuardar->GetId());
	menuArchivo->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( winPrincipal::OnCargar ), this, menuCargar->GetId());
	menuArchivo->Bind(wxEVT_COMMAND_MENU_SELECTED, wxCommandEventHandler( winPrincipal::OnSalir ), this, menuSalir->GetId());
	m_gridHabitaciones->Connect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( winPrincipal::OnSeleccionHabitacion ), NULL, this );
	m_choiceHabTipo->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( winPrincipal::OnTipoHabitacionChanged ), NULL, this );
	btnHabAgregar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnAgregarHabitacion ), NULL, this );
	btnHabModificar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnModificarHabitacion ), NULL, this );
	btnHabEliminar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnEliminarHabitacion ), NULL, this );
	btnHabLimpiar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnLimpiarHabitacion ), NULL, this );
	btnHabBuscar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnBuscarHabitacion ), NULL, this );
	btnHabFiltrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnFiltrarHabitaciones ), NULL, this );
	btnHabVerTodas->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnVerTodasHabitaciones ), NULL, this );
	btnHabFiltrarRango->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnFiltrarHabitaciones ), NULL, this );
	m_gridReservas->Connect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( winPrincipal::OnSeleccionReserva ), NULL, this );
	btnResCrear->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCrearReserva ), NULL, this );
	btnResOpciones->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnOpcionesReserva ), NULL, this );
	btnResCalcular->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCalcularTotalReserva ), NULL, this );
	btnResCheckIn->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCheckIn ), NULL, this );
	btnResEliminar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnEliminarReserva ), NULL, this );
	btnResCheckOut->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCheckOut ), NULL, this );
	btnResModificar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnModificarReserva ), NULL, this );
	btnResFiltrar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnFiltrarReservas ), NULL, this );
	btnResVerTodas->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnVerTodasReservas ), NULL, this );
	m_gridHuespedes->Connect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( winPrincipal::OnSeleccionHuesped ), NULL, this );
	btnHueAgregar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnAgregarHuesped ), NULL, this );
	btnHueModificar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnModificarHuesped ), NULL, this );
	btnHueLimpiar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnLimpiarHuesped ), NULL, this );
	btnHueEliminar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnEliminarHuesped ), NULL, this );
	btnHueBuscar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnBuscarHuesped ), NULL, this );
	btnHueVerTodos->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnVerTodosHuespedes ), NULL, this );
	btnEstCalcular->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCalcularEstadisticas ), NULL, this );
	m_choiceSimVelocidad->Connect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( winPrincipal::OnSimVelocidad ), NULL, this );
	btnSimPlay->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnSimPlay ), NULL, this );
	btnSimPausa->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnSimPausa ), NULL, this );
	btnEstComprobante->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnGenerarComprobante ), NULL, this );
	btnEstExportarClientes->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnExportarClientesExcel ), NULL, this );
}

winPrincipal::~winPrincipal()
{
	// Disconnect Events
	m_gridHabitaciones->Disconnect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( winPrincipal::OnSeleccionHabitacion ), NULL, this );
	m_choiceHabTipo->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( winPrincipal::OnTipoHabitacionChanged ), NULL, this );
	btnHabAgregar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnAgregarHabitacion ), NULL, this );
	btnHabModificar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnModificarHabitacion ), NULL, this );
	btnHabEliminar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnEliminarHabitacion ), NULL, this );
	btnHabLimpiar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnLimpiarHabitacion ), NULL, this );
	btnHabBuscar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnBuscarHabitacion ), NULL, this );
	btnHabFiltrar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnFiltrarHabitaciones ), NULL, this );
	btnHabVerTodas->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnVerTodasHabitaciones ), NULL, this );
	btnHabFiltrarRango->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnFiltrarHabitaciones ), NULL, this );
	m_gridReservas->Disconnect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( winPrincipal::OnSeleccionReserva ), NULL, this );
	btnResCrear->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCrearReserva ), NULL, this );
	btnResOpciones->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnOpcionesReserva ), NULL, this );
	btnResCalcular->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCalcularTotalReserva ), NULL, this );
	btnResCheckIn->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCheckIn ), NULL, this );
	btnResEliminar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnEliminarReserva ), NULL, this );
	btnResCheckOut->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCheckOut ), NULL, this );
	btnResModificar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnModificarReserva ), NULL, this );
	btnResFiltrar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnFiltrarReservas ), NULL, this );
	btnResVerTodas->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnVerTodasReservas ), NULL, this );
	m_gridHuespedes->Disconnect( wxEVT_GRID_CELL_LEFT_CLICK, wxGridEventHandler( winPrincipal::OnSeleccionHuesped ), NULL, this );
	btnHueAgregar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnAgregarHuesped ), NULL, this );
	btnHueModificar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnModificarHuesped ), NULL, this );
	btnHueLimpiar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnLimpiarHuesped ), NULL, this );
	btnHueEliminar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnEliminarHuesped ), NULL, this );
	btnHueBuscar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnBuscarHuesped ), NULL, this );
	btnHueVerTodos->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnVerTodosHuespedes ), NULL, this );
	btnEstCalcular->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnCalcularEstadisticas ), NULL, this );
	m_choiceSimVelocidad->Disconnect( wxEVT_COMMAND_CHOICE_SELECTED, wxCommandEventHandler( winPrincipal::OnSimVelocidad ), NULL, this );
	btnSimPlay->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnSimPlay ), NULL, this );
	btnSimPausa->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnSimPausa ), NULL, this );
	btnEstComprobante->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnGenerarComprobante ), NULL, this );
	btnEstExportarClientes->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( winPrincipal::OnExportarClientesExcel ), NULL, this );

}

MyDialog1::MyDialog1( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer13;
	bSizer13 = new wxBoxSizer( wxVERTICAL );

	m_staticText33 = new wxStaticText( this, wxID_ANY, wxT("Seleccione una opción de alojamiento:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText33->Wrap( -1 );
	bSizer13->Add( m_staticText33, 0, wxALL, 5 );

	wxBoxSizer* bSizer14;
	bSizer14 = new wxBoxSizer( wxHORIZONTAL );

	wxStaticBoxSizer* sbSizerOp1;
	sbSizerOp1 = new wxStaticBoxSizer( wxVERTICAL, this, wxT("Opcion 1") );

	wxFlexGridSizer* fgSizerOp1;
	fgSizerOp1 = new wxFlexGridSizer( 0, 2, 0, 0 );
	fgSizerOp1->SetFlexibleDirection( wxBOTH );
	fgSizerOp1->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticText34 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("Tipo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText34->Wrap( -1 );
	fgSizerOp1->Add( m_staticText34, 0, wxALL, 5 );

	m_staticText41 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText41->Wrap( -1 );
	fgSizerOp1->Add( m_staticText41, 0, wxALL, 5 );

	m_staticText42 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("Habitaciones:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText42->Wrap( -1 );
	fgSizerOp1->Add( m_staticText42, 0, wxALL, 5 );

	m_staticText43 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText43->Wrap( -1 );
	fgSizerOp1->Add( m_staticText43, 0, wxALL, 5 );

	m_staticText44 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("Personas:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText44->Wrap( -1 );
	fgSizerOp1->Add( m_staticText44, 0, wxALL, 5 );

	m_staticText45 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText45->Wrap( -1 );
	fgSizerOp1->Add( m_staticText45, 0, wxALL, 5 );

	m_staticText46 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("Capacidad:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText46->Wrap( -1 );
	fgSizerOp1->Add( m_staticText46, 0, wxALL, 5 );

	m_staticText47 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText47->Wrap( -1 );
	fgSizerOp1->Add( m_staticText47, 0, wxALL, 5 );

	m_staticText35 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("Ocupación:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText35->Wrap( -1 );
	fgSizerOp1->Add( m_staticText35, 0, wxALL, 5 );

	m_staticText36 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText36->Wrap( -1 );
	fgSizerOp1->Add( m_staticText36, 0, wxALL, 5 );

	m_staticText37 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("Noches:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText37->Wrap( -1 );
	fgSizerOp1->Add( m_staticText37, 0, wxALL, 5 );

	m_staticText38 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText38->Wrap( -1 );
	fgSizerOp1->Add( m_staticText38, 0, wxALL, 5 );

	m_staticText39 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("Precios:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText39->Wrap( -1 );
	fgSizerOp1->Add( m_staticText39, 0, wxALL, 5 );

	m_staticText40 = new wxStaticText( sbSizerOp1->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText40->Wrap( -1 );
	fgSizerOp1->Add( m_staticText40, 0, wxALL, 5 );


	sbSizerOp1->Add( fgSizerOp1, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizer13;
	sbSizer13 = new wxStaticBoxSizer( wxVERTICAL, sbSizerOp1->GetStaticBox(), wxEmptyString );

	m_button23 = new wxButton( sbSizer13->GetStaticBox(), wxID_ANY, wxT("Seleccionar 1"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizer13->Add( m_button23, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	sbSizerOp1->Add( sbSizer13, 0, wxEXPAND, 5 );


	bSizer14->Add( sbSizerOp1, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerOp2;
	sbSizerOp2 = new wxStaticBoxSizer( wxVERTICAL, this, wxT("Opcion 2") );

	wxFlexGridSizer* fgSizerOp11;
	fgSizerOp11 = new wxFlexGridSizer( 0, 2, 0, 0 );
	fgSizerOp11->SetFlexibleDirection( wxBOTH );
	fgSizerOp11->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticText341 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("Tipo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText341->Wrap( -1 );
	fgSizerOp11->Add( m_staticText341, 0, wxALL, 5 );

	m_staticText411 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText411->Wrap( -1 );
	fgSizerOp11->Add( m_staticText411, 0, wxALL, 5 );

	m_staticText421 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("Habitaciones:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText421->Wrap( -1 );
	fgSizerOp11->Add( m_staticText421, 0, wxALL, 5 );

	m_staticText431 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText431->Wrap( -1 );
	fgSizerOp11->Add( m_staticText431, 0, wxALL, 5 );

	m_staticText441 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("Personas:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText441->Wrap( -1 );
	fgSizerOp11->Add( m_staticText441, 0, wxALL, 5 );

	m_staticText451 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText451->Wrap( -1 );
	fgSizerOp11->Add( m_staticText451, 0, wxALL, 5 );

	m_staticText461 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("Capacidad:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText461->Wrap( -1 );
	fgSizerOp11->Add( m_staticText461, 0, wxALL, 5 );

	m_staticText471 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText471->Wrap( -1 );
	fgSizerOp11->Add( m_staticText471, 0, wxALL, 5 );

	m_staticText351 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("Ocupación:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText351->Wrap( -1 );
	fgSizerOp11->Add( m_staticText351, 0, wxALL, 5 );

	m_staticText361 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText361->Wrap( -1 );
	fgSizerOp11->Add( m_staticText361, 0, wxALL, 5 );

	m_staticText371 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("Noches:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText371->Wrap( -1 );
	fgSizerOp11->Add( m_staticText371, 0, wxALL, 5 );

	m_staticText381 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText381->Wrap( -1 );
	fgSizerOp11->Add( m_staticText381, 0, wxALL, 5 );

	m_staticText391 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("Precios:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText391->Wrap( -1 );
	fgSizerOp11->Add( m_staticText391, 0, wxALL, 5 );

	m_staticText401 = new wxStaticText( sbSizerOp2->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText401->Wrap( -1 );
	fgSizerOp11->Add( m_staticText401, 0, wxALL, 5 );


	sbSizerOp2->Add( fgSizerOp11, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizer131;
	sbSizer131 = new wxStaticBoxSizer( wxVERTICAL, sbSizerOp2->GetStaticBox(), wxEmptyString );

	m_button231 = new wxButton( sbSizer131->GetStaticBox(), wxID_ANY, wxT("Seleccionar 2"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizer131->Add( m_button231, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	sbSizerOp2->Add( sbSizer131, 0, wxEXPAND, 5 );


	bSizer14->Add( sbSizerOp2, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizerOp3;
	sbSizerOp3 = new wxStaticBoxSizer( wxVERTICAL, this, wxT("Opcion 3") );

	wxFlexGridSizer* fgSizerOp12;
	fgSizerOp12 = new wxFlexGridSizer( 0, 2, 0, 0 );
	fgSizerOp12->SetFlexibleDirection( wxBOTH );
	fgSizerOp12->SetNonFlexibleGrowMode( wxFLEX_GROWMODE_SPECIFIED );

	m_staticText342 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("Tipo:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText342->Wrap( -1 );
	fgSizerOp12->Add( m_staticText342, 0, wxALL, 5 );

	m_staticText412 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText412->Wrap( -1 );
	fgSizerOp12->Add( m_staticText412, 0, wxALL, 5 );

	m_staticText422 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("Habitaciones:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText422->Wrap( -1 );
	fgSizerOp12->Add( m_staticText422, 0, wxALL, 5 );

	m_staticText432 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText432->Wrap( -1 );
	fgSizerOp12->Add( m_staticText432, 0, wxALL, 5 );

	m_staticText442 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("Personas:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText442->Wrap( -1 );
	fgSizerOp12->Add( m_staticText442, 0, wxALL, 5 );

	m_staticText452 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText452->Wrap( -1 );
	fgSizerOp12->Add( m_staticText452, 0, wxALL, 5 );

	m_staticText462 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("Capacidad:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText462->Wrap( -1 );
	fgSizerOp12->Add( m_staticText462, 0, wxALL, 5 );

	m_staticText472 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText472->Wrap( -1 );
	fgSizerOp12->Add( m_staticText472, 0, wxALL, 5 );

	m_staticText352 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("Ocupación:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText352->Wrap( -1 );
	fgSizerOp12->Add( m_staticText352, 0, wxALL, 5 );

	m_staticText362 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText362->Wrap( -1 );
	fgSizerOp12->Add( m_staticText362, 0, wxALL, 5 );

	m_staticText372 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("Noches:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText372->Wrap( -1 );
	fgSizerOp12->Add( m_staticText372, 0, wxALL, 5 );

	m_staticText382 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText382->Wrap( -1 );
	fgSizerOp12->Add( m_staticText382, 0, wxALL, 5 );

	m_staticText392 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("Precios:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText392->Wrap( -1 );
	fgSizerOp12->Add( m_staticText392, 0, wxALL, 5 );

	m_staticText402 = new wxStaticText( sbSizerOp3->GetStaticBox(), wxID_ANY, wxT("MyLabel"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText402->Wrap( -1 );
	fgSizerOp12->Add( m_staticText402, 0, wxALL, 5 );


	sbSizerOp3->Add( fgSizerOp12, 1, wxEXPAND, 5 );

	wxStaticBoxSizer* sbSizer132;
	sbSizer132 = new wxStaticBoxSizer( wxVERTICAL, sbSizerOp3->GetStaticBox(), wxEmptyString );

	m_button232 = new wxButton( sbSizer132->GetStaticBox(), wxID_ANY, wxT("Seleccionar 3"), wxDefaultPosition, wxDefaultSize, 0 );
	sbSizer132->Add( m_button232, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );


	sbSizerOp3->Add( sbSizer132, 0, wxEXPAND, 5 );


	bSizer14->Add( sbSizerOp3, 1, wxEXPAND, 5 );


	bSizer13->Add( bSizer14, 1, wxEXPAND, 5 );


	this->SetSizer( bSizer13 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	m_button23->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyDialog1::OnSeleccionar1 ), NULL, this );
	m_button231->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyDialog1::OnSeleccionar2 ), NULL, this );
	m_button232->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyDialog1::OnSeleccionar3 ), NULL, this );
}

MyDialog1::~MyDialog1()
{
	// Disconnect Events
	m_button23->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyDialog1::OnSeleccionar1 ), NULL, this );
	m_button231->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyDialog1::OnSeleccionar2 ), NULL, this );
	m_button232->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( MyDialog1::OnSeleccionar3 ), NULL, this );

}

LoginDialog::LoginDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer25;
	bSizer25 = new wxBoxSizer( wxVERTICAL );

	m_bitmap2 = new wxStaticBitmap( this, wxID_ANY, wxBitmap( wxT("../splash_1120x423.jpeg"), wxBITMAP_TYPE_ANY ), wxDefaultPosition, wxSize( 1074,405 ), 0 );
	m_bitmap2->SetMaxSize( wxSize( 1000,800 ) );

	bSizer25->Add( m_bitmap2, 1, wxALL, 5 );

	wxBoxSizer* SizerLogin;
	SizerLogin = new wxBoxSizer( wxHORIZONTAL );

	wxBoxSizer* bSizer19;
	bSizer19 = new wxBoxSizer( wxHORIZONTAL );

	m_staticTextLogin = new wxStaticText( this, wxID_ANY, wxT("Acceso al sistema"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextLogin->Wrap( -1 );
	bSizer19->Add( m_staticTextLogin, 1, wxALL|wxALIGN_CENTER_HORIZONTAL|wxALIGN_CENTER_VERTICAL, 5 );


	SizerLogin->Add( bSizer19, 1, wxEXPAND, 5 );

	wxBoxSizer* bSizer24;
	bSizer24 = new wxBoxSizer( wxHORIZONTAL );

	m_staticTextUsuario = new wxStaticText( this, wxID_ANY, wxT("Usuario:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextUsuario->Wrap( -1 );
	bSizer24->Add( m_staticTextUsuario, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_txtUsuario = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizer24->Add( m_txtUsuario, 0, wxALL, 5 );

	m_staticTextClave = new wxStaticText( this, wxID_ANY, wxT("Clave:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextClave->Wrap( -1 );
	bSizer24->Add( m_staticTextClave, 0, wxALL|wxALIGN_CENTER_VERTICAL, 5 );

	m_txtClave = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, wxTE_PASSWORD );
	bSizer24->Add( m_txtClave, 0, wxALL, 5 );


	SizerLogin->Add( bSizer24, 1, wxEXPAND, 5 );

	wxBoxSizer* SizerBtns;
	SizerBtns = new wxBoxSizer( wxHORIZONTAL );

	btnIngresar = new wxButton( this, wxID_ANY, wxT("Ingresar"), wxDefaultPosition, wxDefaultSize, 0 );
	SizerBtns->Add( btnIngresar, 0, wxALL, 5 );

	btnCancelar = new wxButton( this, wxID_ANY, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	SizerBtns->Add( btnCancelar, 0, wxALL, 5 );


	SizerLogin->Add( SizerBtns, 0, wxEXPAND, 5 );


	bSizer25->Add( SizerLogin, 0, wxALIGN_CENTER_HORIZONTAL, 5 );


	this->SetSizer( bSizer25 );
	this->Layout();

	this->Centre( wxBOTH );

	// Connect Events
	btnIngresar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnIngresar ), NULL, this );
	btnCancelar->Connect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnCancelar ), NULL, this );
}

LoginDialog::~LoginDialog()
{
	// Disconnect Events
	btnIngresar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnIngresar ), NULL, this );
	btnCancelar->Disconnect( wxEVT_COMMAND_BUTTON_CLICKED, wxCommandEventHandler( LoginDialog::OnCancelar ), NULL, this );

}

CheckInDialog::CheckInDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizer17;
	bSizer17 = new wxBoxSizer( wxVERTICAL );

	m_staticText81 = new wxStaticText( this, wxID_ANY, wxT("Check-in: Habitación X, Y persona(s), Z noche(s). Registre los datos de todas las personas hospedadas:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticText81->Wrap( -1 );
	bSizer17->Add( m_staticText81, 0, wxALL, 5 );

	m_scrolledWindow1 = new wxScrolledWindow( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, wxHSCROLL|wxVSCROLL );
	m_scrolledWindow1->SetScrollRate( 5, 5 );
	wxBoxSizer* sizerHuespedes;
	sizerHuespedes = new wxBoxSizer( wxVERTICAL );


	m_scrolledWindow1->SetSizer( sizerHuespedes );
	m_scrolledWindow1->Layout();
	sizerHuespedes->Fit( m_scrolledWindow1 );
	bSizer17->Add( m_scrolledWindow1, 1, wxEXPAND | wxALL, 5 );

	m_button30 = new wxButton( this, wxID_ANY, wxT("Registrar check-in"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizer17->Add( m_button30, 0, wxALL, 5 );


	this->SetSizer( bSizer17 );
	this->Layout();
	bSizer17->Fit( this );

	this->Centre( wxBOTH );
}

CheckInDialog::~CheckInDialog()
{
}

PagoDialog::PagoDialog( wxWindow* parent, wxWindowID id, const wxString& title, const wxPoint& pos, const wxSize& size, long style ) : wxDialog( parent, id, title, pos, size, style )
{
	this->SetSizeHints( wxDefaultSize, wxDefaultSize );

	wxBoxSizer* bSizerPago;
	bSizerPago = new wxBoxSizer( wxVERTICAL );

	m_staticTextPagoInfo = new wxStaticText( this, wxID_ANY, wxT("Reserva: Habitacion X. Total: $0.00. Pagado: $0.00. Pendiente: $0.00."), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextPagoInfo->Wrap( -1 );
	bSizerPago->Add( m_staticTextPagoInfo, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	m_staticTextPagoMonto = new wxStaticText( this, wxID_ANY, wxT("Monto (negativo = devolucion):"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextPagoMonto->Wrap( -1 );
	bSizerPago->Add( m_staticTextPagoMonto, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	m_txtPagoMonto = new wxTextCtrl( this, wxID_ANY, wxEmptyString, wxDefaultPosition, wxDefaultSize, 0 );
	bSizerPago->Add( m_txtPagoMonto, 0, wxALL|wxEXPAND, 5 );

	m_staticTextPagoMetodo = new wxStaticText( this, wxID_ANY, wxT("Medio de pago:"), wxDefaultPosition, wxDefaultSize, 0 );
	m_staticTextPagoMetodo->Wrap( -1 );
	bSizerPago->Add( m_staticTextPagoMetodo, 0, wxALL|wxALIGN_CENTER_HORIZONTAL, 5 );

	wxString m_choicePagoMetodoChoices[] = { wxT("Efectivo"), wxT("Tarjeta"), wxT("Transferencia"), wxT("Otro") };
	int m_choicePagoMetodoNChoices = sizeof( m_choicePagoMetodoChoices ) / sizeof( wxString );
	m_choicePagoMetodo = new wxChoice( this, wxID_ANY, wxDefaultPosition, wxDefaultSize, m_choicePagoMetodoNChoices, m_choicePagoMetodoChoices, 0 );
	m_choicePagoMetodo->SetSelection( 0 );
	bSizerPago->Add( m_choicePagoMetodo, 0, wxALL, 5 );

	wxBoxSizer* bSizerPagoBotones;
	bSizerPagoBotones = new wxBoxSizer( wxHORIZONTAL );

	m_buttonPagoConfirmar = new wxButton( this, wxID_ANY, wxT("Registrar pago"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerPagoBotones->Add( m_buttonPagoConfirmar, 0, wxALL, 5 );

	m_buttonPagoCancelar = new wxButton( this, wxID_ANY, wxT("Cancelar"), wxDefaultPosition, wxDefaultSize, 0 );
	bSizerPagoBotones->Add( m_buttonPagoCancelar, 0, wxALL, 5 );


	bSizerPago->Add( bSizerPagoBotones, 1, wxEXPAND, 5 );


	this->SetSizer( bSizerPago );
	this->Layout();
	bSizerPago->Fit( this );

	this->Centre( wxBOTH );
}

PagoDialog::~PagoDialog()
{
}
