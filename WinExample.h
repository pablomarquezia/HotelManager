#ifndef WIN_EXAMPLE_H
#define WIN_EXAMPLE_H
#include "wxfb_project.h"

// Clase de ejemplo que quedó del proyecto original de wxFormBuilder.
// Se conserva para que el proyecto compile, pero la ventana real es WinHotel.
class WinExample : public winPrincipal {
protected:
	void OnSimVelocidad( wxCommandEvent& event )  override;
	void OnSimPlay( wxCommandEvent& event )  override;
	void OnSimPausa( wxCommandEvent& event )  override;
	void OnModificarReserva( wxCommandEvent& event )  override;
	void OnCheckInReserva( wxCommandEvent& event );
	void OnCheckOutReserva( wxCommandEvent& event );
	void OnCheckIn( wxCommandEvent& event );
	void OnCheckOut( wxCommandEvent& event );
	void OnOpcionesReserva( wxCommandEvent& event )  override;
	void OnGuardar( wxCommandEvent& event )  override;
	void OnCargar( wxCommandEvent& event )  override;
	void OnSalir( wxCommandEvent& event )  override;
	void OnSeleccionHabitacion( wxGridEvent& event )  override;
	void OnTipoHabitacionChanged( wxCommandEvent& event )  override;
	void OnAgregarHabitacion( wxCommandEvent& event )  override;
	void OnModificarHabitacion( wxCommandEvent& event )  override;
	void OnEliminarHabitacion( wxCommandEvent& event )  override;
	void OnLimpiarHabitacion( wxCommandEvent& event )  override;
	void OnBuscarHabitacion( wxCommandEvent& event )  override;
	void OnFiltrarHabitaciones( wxCommandEvent& event )  override;
	void OnVerTodasHabitaciones( wxCommandEvent& event )  override;
	void OnSeleccionReserva( wxGridEvent& event )  override;
	void OnCrearReserva( wxCommandEvent& event )  override;
	void OnCalcularTotalReserva( wxCommandEvent& event )  override;
	void OnEliminarReserva( wxCommandEvent& event )  override;
	void OnFiltrarReservas( wxCommandEvent& event )  override;
	void OnVerTodasReservas( wxCommandEvent& event )  override;
	void OnSeleccionHuesped( wxGridEvent& event )  override;
	void OnAgregarHuesped( wxCommandEvent& event )  override;
	void OnModificarHuesped( wxCommandEvent& event )  override;
	void OnEliminarHuesped( wxCommandEvent& event )  override;
	void OnLimpiarHuesped( wxCommandEvent& event )  override;
	void OnBuscarHuesped( wxCommandEvent& event )  override;
	void OnVerTodosHuespedes( wxCommandEvent& event )  override;
	void OnCalcularEstadisticas( wxCommandEvent& event )  override;
	void OnGenerarComprobante( wxCommandEvent& event )  override;

public:
	WinExample(wxWindow *parent=NULL);
	void OnButtonClose(wxCommandEvent &evt);
};

#endif
