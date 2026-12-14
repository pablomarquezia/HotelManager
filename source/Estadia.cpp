#include "Estadia.h"

Estadia::Estadia()
	: m_idReserva(0), m_numeroHabitacion(0), m_fechaCheckIn(), m_fechaCheckOut(),
	  m_estado(EstadoEstadia::EnCurso), m_cantidadHuespedes(0),
	  m_usuarioCheckIn(), m_usuarioCheckOut(), m_observaciones() {}

Estadia::Estadia(unsigned int idReserva, unsigned int numeroHabitacion,
				 const Fecha& fechaCheckIn, unsigned int cantidadHuespedes,
				 const std::vector<std::string>& nombresHuespedes,
				 const std::string& usuarioCheckIn)
	: m_idReserva(idReserva), m_numeroHabitacion(numeroHabitacion),
	  m_fechaCheckIn(fechaCheckIn), m_fechaCheckOut(),
	  m_estado(EstadoEstadia::EnCurso), m_cantidadHuespedes(cantidadHuespedes),
	  m_nombresHuespedes(nombresHuespedes), m_dnisHuespedes(),
	  m_usuarioCheckIn(usuarioCheckIn), m_usuarioCheckOut(), m_observaciones() {}

unsigned int Estadia::getIdReserva() const { return m_idReserva; }
unsigned int Estadia::getNumeroHabitacion() const { return m_numeroHabitacion; }
const Fecha& Estadia::getFechaCheckIn() const { return m_fechaCheckIn; }
const Fecha& Estadia::getFechaCheckOut() const { return m_fechaCheckOut; }
EstadoEstadia Estadia::getEstado() const { return m_estado; }
unsigned int Estadia::getCantidadHuespedes() const { return m_cantidadHuespedes; }
const std::vector<std::string>& Estadia::getNombresHuespedes() const { return m_nombresHuespedes; }
const std::vector<unsigned int>& Estadia::getDnisHuespedes() const { return m_dnisHuespedes; }
const std::string& Estadia::getUsuarioCheckIn() const { return m_usuarioCheckIn; }
const std::string& Estadia::getUsuarioCheckOut() const { return m_usuarioCheckOut; }
const std::string& Estadia::getObservaciones() const { return m_observaciones; }

bool Estadia::setIdReserva(unsigned int id) { m_idReserva = id; return true; }
bool Estadia::setNumeroHabitacion(unsigned int numero) { m_numeroHabitacion = numero; return true; }
bool Estadia::setFechaCheckIn(const Fecha& fecha) { m_fechaCheckIn = fecha; return true; }
bool Estadia::setFechaCheckOut(const Fecha& fecha) { m_fechaCheckOut = fecha; return true; }
bool Estadia::setEstado(EstadoEstadia estado) { m_estado = estado; return true; }
bool Estadia::setCantidadHuespedes(unsigned int cantidad) { m_cantidadHuespedes = cantidad; return true; }
bool Estadia::setUsuarioCheckIn(const std::string& usuario) { m_usuarioCheckIn = usuario; return true; }
bool Estadia::setUsuarioCheckOut(const std::string& usuario) { m_usuarioCheckOut = usuario; return true; }
bool Estadia::setObservaciones(const std::string& observaciones) { m_observaciones = observaciones; return true; }

void Estadia::agregarNombre(const std::string& nombre) { m_nombresHuespedes.push_back(nombre); }
void Estadia::agregarDni(unsigned int dni) { m_dnisHuespedes.push_back(dni); }
void Estadia::limpiarNombres() { m_nombresHuespedes.clear(); }
void Estadia::limpiarDnis() { m_dnisHuespedes.clear(); }