#ifndef RESERVA_REPOSITORY_H
#define RESERVA_REPOSITORY_H

#include "Reserva.h"
#include <vector>
#include <string>

struct ReservaMeta {
	unsigned int id = 0;
	float precioNoche = 0.0f;
	bool tarifaPorPersona = false;
};

class ReservaRepository {
public:
	ReservaRepository() = default;
	virtual ~ReservaRepository() = default;

	// Carga y guarda reservas.dat (formato histórico)
	bool CargarReservas(std::vector<Reserva>& reservas, const std::string& ruta);
	bool GuardarReservas(const std::vector<Reserva>& reservas, const std::string& ruta);

	// Carga y guarda reservas_meta.dat (ID + precio congelado)
	bool CargarMeta(std::vector<ReservaMeta>& meta, const std::string& ruta);
	bool GuardarMeta(const std::vector<Reserva>& reservas, const std::string& ruta);
};

#endif