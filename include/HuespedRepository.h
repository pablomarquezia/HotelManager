#ifndef HUESPED_REPOSITORY_H
#define HUESPED_REPOSITORY_H

#include "Huesped.h"
#include <vector>
#include <string>

class HuespedRepository {
public:
	HuespedRepository() = default;
	virtual ~HuespedRepository() = default;

	bool Guardar(const std::vector<Huesped>& huespedes, const std::string& ruta);
	bool Cargar(std::vector<Huesped>& huespedes, const std::string& ruta);
};

#endif