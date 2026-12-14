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

class Estadia {
private:
	unsigned int m_idReserva;
	unsigned int m_numeroHabitacion;
	Fecha m_fechaCheckIn;
	Fecha m_fechaCheckOut;
	EstadoEstadia m_estado;
	unsigned int m_cantidadHuespedes;
	std::vector<std::string> m_nombresHuespedes;
	std::vector<unsigned int> m_dnisHuespedes;
	std::string m_usuarioCheckIn;
	std::string m_usuarioCheckOut;
	std::string m_observaciones;

public:
	Estadia();
	Estadia(unsigned int idReserva, unsigned int numeroHabitacion,
	        const Fecha& fechaCheckIn, unsigned int cantidadHuespedes,
	        const std::vector<std::string>& nombresHuespedes,
	        const std::string& usuarioCheckIn);

	// Getters
	unsigned int getIdReserva() const;
	unsigned int getNumeroHabitacion() const;
	const Fecha& getFechaCheckIn() const;
	const Fecha& getFechaCheckOut() const;
	EstadoEstadia getEstado() const;
	unsigned int getCantidadHuespedes() const;
	const std::vector<std::string>& getNombresHuespedes() const;
	const std::vector<unsigned int>& getDnisHuespedes() const;
	const std::string& getUsuarioCheckIn() const;
	const std::string& getUsuarioCheckOut() const;
	const std::string& getObservaciones() const;

	// Mutadores
	bool setIdReserva(unsigned int id);
	bool setNumeroHabitacion(unsigned int numero);
	bool setFechaCheckIn(const Fecha& fecha);
	bool setFechaCheckOut(const Fecha& fecha);
	bool setEstado(EstadoEstadia estado);
	bool setCantidadHuespedes(unsigned int cantidad);
	bool setUsuarioCheckIn(const std::string& usuario);
	bool setUsuarioCheckOut(const std::string& usuario);
	bool setObservaciones(const std::string& observaciones);

	void agregarNombre(const std::string& nombre);
	void agregarDni(unsigned int dni);
	void limpiarNombres();
	void limpiarDnis();
};

#endif