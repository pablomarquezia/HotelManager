#ifndef ESTADIA_H
#define ESTADIA_H

#include "Fecha.h"
#include <string>
#include <vector>

enum class EstadoEstadia {
	EnCurso,
	Finalizada,
	Cancelada,
	NoShow
};

inline std::string EstadoEstadiaAString(EstadoEstadia estado) {
	switch (estado) {
		case EstadoEstadia::EnCurso:    return "En curso";
		case EstadoEstadia::Finalizada: return "Finalizada";
		case EstadoEstadia::Cancelada:  return "Cancelada";
		case EstadoEstadia::NoShow:     return "No-show";
	}
	return "En curso";
}

struct Estadia {
	unsigned int idReserva;
	unsigned int numeroHabitacion;
	Fecha fechaCheckIn;
	Fecha fechaCheckOut;
	EstadoEstadia estado;
	unsigned int cantidadHuespedes;
	std::vector<std::string> nombresHuespedes;
	std::vector<unsigned int> dnisHuespedes;
	std::string usuarioCheckIn;
	std::string usuarioCheckOut;
	std::string observaciones;

	Estadia()
		: idReserva(0), numeroHabitacion(0), fechaCheckIn(), fechaCheckOut(),
		  estado(EstadoEstadia::EnCurso), cantidadHuespedes(0) {}

	Estadia(unsigned int idReserva, unsigned int numeroHabitacion,
	        const Fecha& fechaCheckIn, unsigned int cantidadHuespedes,
	        const std::vector<std::string>& nombresHuespedes,
	        const std::string& usuarioCheckIn)
		: idReserva(idReserva), numeroHabitacion(numeroHabitacion),
		  fechaCheckIn(fechaCheckIn), fechaCheckOut(),
		  estado(EstadoEstadia::EnCurso), cantidadHuespedes(cantidadHuespedes),
		  nombresHuespedes(nombresHuespedes), usuarioCheckIn(usuarioCheckIn) {}
};

#endif
