#ifndef PAGO_REPOSITORY_H
#define PAGO_REPOSITORY_H

#include "Pago.h"
#include <vector>
#include <string>

class PagoRepository {
public:
	PagoRepository() = default;
	virtual ~PagoRepository() = default;

	bool Guardar(const std::vector<Pago>& pagos, const std::string& ruta);
	bool Cargar(std::vector<Pago>& pagos, const std::string& ruta);
};

#endif