#include "WinExample.h"

WinExample::WinExample(wxWindow *parent) : winPrincipal(parent){
	
}

void WinExample::OnButtonClose( wxCommandEvent& event ) { 
	Close();
}

void WinExample::OnGuardar( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnCargar( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnSalir( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnSeleccionHabitacion( wxGridEvent& event )  {
	event.Skip();
}

void WinExample::OnTipoHabitacionChanged( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnAgregarHabitacion( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnModificarHabitacion( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnEliminarHabitacion( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnLimpiarHabitacion( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnBuscarHabitacion( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnFiltrarHabitaciones( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnVerTodasHabitaciones( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnSeleccionReserva( wxGridEvent& event )  {
	event.Skip();
}

void WinExample::OnCrearReserva( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnCalcularTotalReserva( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnEliminarReserva( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnFiltrarReservas( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnVerTodasReservas( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnSeleccionHuesped( wxGridEvent& event )  {
	event.Skip();
}

void WinExample::OnAgregarHuesped( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnModificarHuesped( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnEliminarHuesped( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnLimpiarHuesped( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnBuscarHuesped( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnVerTodosHuespedes( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnCalcularEstadisticas( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnGenerarComprobante( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnOpcionesReserva( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnCheckInReserva( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnCheckOutReserva( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnCheckIn( wxCommandEvent& event )  {
	OnCheckInReserva(event);
}

void WinExample::OnCheckOut( wxCommandEvent& event )  {
	OnCheckOutReserva(event);
}

void WinExample::OnModificarReserva( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnSimVelocidad( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnSimPlay( wxCommandEvent& event )  {
	event.Skip();
}

void WinExample::OnSimPausa( wxCommandEvent& event )  {
	event.Skip();
}

