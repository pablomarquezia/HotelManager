#include "PagoRepository.h"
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

bool PagoRepository::Guardar(const std::vector<Pago>& pagos, const std::string& ruta) {
	std::ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int cantidad = static_cast<unsigned int>(pagos.size());
	if (!EscribirBinario(out, cantidad)) {
		return false;
	}

	for (const Pago& p : pagos) {
		unsigned int metodo = static_cast<unsigned int>(p.getMetodo());
		unsigned int tipo = static_cast<unsigned int>(p.getTipo());
		if (!EscribirBinario(out, p.getId()) ||
		    !EscribirBinario(out, p.getIdReserva()) ||
		    !EscribirBinario(out, p.getFecha()) ||
		    !EscribirBinario(out, p.getMonto()) ||
		    !EscribirBinario(out, metodo) ||
		    !EscribirBinario(out, tipo) ||
		    !EscribirCadena(out, p.getUsuario()) ||
		    !EscribirCadena(out, p.getObservaciones())) {
			return false;
		}
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool PagoRepository::Cargar(std::vector<Pago>& pagos, const std::string& ruta) {
	pagos.clear();
	std::ifstream in(ruta.c_str(), std::ios::binary);
	if (!in) return false;

	unsigned int cantidad = 0;
	if (!LeerBinario(in, cantidad)) {
		return false;
	}

	for (unsigned int i = 0; i < cantidad; ++i) {
		Pago p;
		unsigned int id = 0, idReserva = 0, metodo = 0, tipo = 0;
		Fecha fecha;
		float monto = 0.0f;
		std::string usuario, observaciones;
		if (!LeerBinario(in, id) ||
		    !LeerBinario(in, idReserva) ||
		    !LeerBinario(in, fecha) ||
		    !LeerBinario(in, monto) ||
		    !LeerBinario(in, metodo) ||
		    !LeerBinario(in, tipo) ||
		    !LeerCadena(in, usuario) ||
		    !LeerCadena(in, observaciones)) {
			break;
		}
		p.setId(id);
		p.setIdReserva(idReserva);
		p.setFecha(fecha);
		p.setMonto(monto < 0.0f ? -monto : monto);
		p.setMetodo((metodo <= static_cast<unsigned int>(MetodoPago::Otro))
			? static_cast<MetodoPago>(metodo) : MetodoPago::Otro);
		p.setTipo((tipo <= static_cast<unsigned int>(TipoPago::Devolucion))
			? static_cast<TipoPago>(tipo) : TipoPago::Saldo);
		p.setUsuario(usuario);
		p.setObservaciones(observaciones);
		pagos.push_back(p);
	}

	return true;
}