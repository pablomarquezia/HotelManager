#include "HuespedRepository.h"
#include <fstream>

namespace {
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

bool HuespedRepository::Guardar(const std::vector<Huesped>& huespedes, const std::string& ruta) {
	std::ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int cantidad = static_cast<unsigned int>(huespedes.size());
	out.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad));

	for (const Huesped& h : huespedes) {
		out.write(reinterpret_cast<const char*>(&h), sizeof(Huesped));
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool HuespedRepository::Cargar(std::vector<Huesped>& huespedes, const std::string& ruta) {
	std::ifstream in(ruta.c_str(), std::ios::binary);
	if (!in) return false;

	huespedes.clear();

	unsigned int cantidad = 0;
	in.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));
	if (!in) return false;

	for (unsigned int i = 0; i < cantidad; ++i) {
		Huesped h;
		in.read(reinterpret_cast<char*>(&h), sizeof(Huesped));
		if (!in) break;
		huespedes.push_back(h);
	}

	return true;
}