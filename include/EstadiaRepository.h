#ifndef ESTADIA_REPOSITORY_H
#define ESTADIA_REPOSITORY_H

#include "Estadia.h"
#include <vector>
#include <string>

class EstadiaRepository {
public:
	EstadiaRepository() = default;
	virtual ~EstadiaRepository() = default;

	bool Guardar(const std::vector<Estadia>& estadias, const std::string& ruta);
	bool Cargar(std::vector<Estadia>& estadias, const std::string& ruta);
};

#endif