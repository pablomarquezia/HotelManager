#include "EstadiaRepository.h"
#include <fstream>

namespace {
	template <typename T>
	bool EscribirBinario(std::ofstream& out, const T& valor) {
		out.write(reinterpret_cast<const char*>(&valor), sizeof(T));
		return out.good();
	}

	template <typename T>
	bool LeerBinario(std::ifstream& in, T& valor) {
		in.read(reinterpret_cast<char*>(&valor), sizeof(T));
		return in.good();
	}

	bool EscribirCadena(std::ofstream& out, const std::string& texto) {
		unsigned int longitud = static_cast<unsigned int>(texto.size());
		if (!EscribirBinario(out, longitud)) return false;
		if (longitud > 0) out.write(texto.data(), longitud);
		return out.good();
	}

	bool LeerCadena(std::ifstream& in, std::string& texto) {
		unsigned int longitud = 0;
		if (!LeerBinario(in, longitud)) return false;
		if (longitud > 100000) return false;
		texto.assign(longitud, '\0');
		if (longitud > 0) in.read(&texto[0], longitud);
		return in.good();
	}

	bool AbrirArchivoTemporal(std::ofstream& out, const std::string& ruta) {
		out.open((ruta + ".tmp").c_str(), std::ios::binary | std::ios::trunc);
		return out.good();
	}

	bool FinalizarArchivoTemporal(std::ofstream& out, const std::string& ruta) {
		out.close();
		if (!out) {
			std::remove((ruta + ".tmp").c_str());
			return false;
		}
		if (std::rename((ruta + ".tmp").c_str(), ruta.c_str()) != 0) {
			std::remove((ruta + ".tmp").c_str());
			return false;
		}
		return true;
	}
}

bool EstadiaRepository::Guardar(const std::vector<Estadia>& estadias, const std::string& ruta) {
	std::ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int cantidad = static_cast<unsigned int>(estadias.size());
	if (!EscribirBinario(out, cantidad)) {
		return false;
	}

	for (const Estadia& e : estadias) {
		unsigned int estado = static_cast<unsigned int>(e.getEstado());
		unsigned int cantidadNombres = static_cast<unsigned int>(e.getNombresHuespedes().size());
		if (!EscribirBinario(out, e.getIdReserva()) ||
		    !EscribirBinario(out, e.getNumeroHabitacion()) ||
		    !EscribirBinario(out, e.getFechaCheckIn()) ||
		    !EscribirBinario(out, e.getFechaCheckOut()) ||
		    !EscribirBinario(out, estado) ||
		    !EscribirBinario(out, e.getCantidadHuespedes()) ||
		    !EscribirCadena(out, e.getUsuarioCheckIn()) ||
		    !EscribirCadena(out, e.getUsuarioCheckOut()) ||
		    !EscribirCadena(out, e.getObservaciones()) ||
		    !EscribirBinario(out, cantidadNombres)) {
			return false;
		}

		for (const std::string& nombre : e.getNombresHuespedes()) {
			if (!EscribirCadena(out, nombre)) return false;
		}

		unsigned int cantidadDnis = static_cast<unsigned int>(e.getDnisHuespedes().size());
		if (!EscribirBinario(out, cantidadDnis)) return false;
		for (unsigned int dni : e.getDnisHuespedes()) {
			if (!EscribirBinario(out, dni)) return false;
		}
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool EstadiaRepository::Cargar(std::vector<Estadia>& estadias, const std::string& ruta) {
	estadias.clear();
	std::ifstream in(ruta.c_str(), std::ios::binary);
	if (!in) return false;

	unsigned int cantidad = 0;
	if (!LeerBinario(in, cantidad)) {
		return false;
	}

	for (unsigned int i = 0; i < cantidad; ++i) {
		Estadia e;
		unsigned int estado = 0;
		unsigned int cantidadNombres = 0;
		unsigned int idReserva = 0, numeroHabitacion = 0, cantidadHuespedes = 0;
		Fecha fechaCheckIn, fechaCheckOut;
		std::string usuarioCheckIn, usuarioCheckOut, observaciones;

		if (!LeerBinario(in, idReserva) ||
		    !LeerBinario(in, numeroHabitacion) ||
		    !LeerBinario(in, fechaCheckIn) ||
		    !LeerBinario(in, fechaCheckOut) ||
		    !LeerBinario(in, estado) ||
		    !LeerBinario(in, cantidadHuespedes) ||
		    !LeerCadena(in, usuarioCheckIn) ||
		    !LeerCadena(in, usuarioCheckOut) ||
		    !LeerCadena(in, observaciones) ||
		    !LeerBinario(in, cantidadNombres)) {
			break;
		}

		e.setIdReserva(idReserva);
		e.setNumeroHabitacion(numeroHabitacion);
		e.setFechaCheckIn(fechaCheckIn);
		e.setFechaCheckOut(fechaCheckOut);
		e.setCantidadHuespedes(cantidadHuespedes);
		e.setUsuarioCheckIn(usuarioCheckIn);
		e.setUsuarioCheckOut(usuarioCheckOut);
		e.setObservaciones(observaciones);

		if (estado > static_cast<unsigned int>(EstadoEstadia::NoShow)) {
			e.setEstado(EstadoEstadia::EnCurso);
		} else {
			e.setEstado(static_cast<EstadoEstadia>(estado));
		}

		if (cantidadNombres > 1000) break;
		e.limpiarNombres();
		for (unsigned int j = 0; j < cantidadNombres; ++j) {
			std::string nombre;
			if (!LeerCadena(in, nombre)) break;
			e.agregarNombre(nombre);
		}
		if (!in) break;

		e.limpiarDnis();
		unsigned int cantidadDnis = 0;
		if (!LeerBinario(in, cantidadDnis)) break;
		if (cantidadDnis > 1000) break;
		for (unsigned int j = 0; j < cantidadDnis; ++j) {
			unsigned int dni = 0;
			if (!LeerBinario(in, dni)) break;
			e.agregarDni(dni);
		}
		if (!in) break;

		if (e.getCantidadHuespedes() == 0) {
			e.setCantidadHuespedes(static_cast<unsigned int>(e.getNombresHuespedes().size()));
		}
		estadias.push_back(e);
	}

	return true;
}