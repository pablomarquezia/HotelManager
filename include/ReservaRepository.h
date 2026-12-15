#ifndef RESERVA_REPOSITORY_H
#define RESERVA_REPOSITORY_H

#include "Reserva.h"
#include <vector>
#include <string>

class ReservaMeta {
private:
	unsigned int m_id = 0;
	float m_precioNoche = 0.0f;
	bool m_tarifaPorPersona = false;

public:
	ReservaMeta() = default;
	ReservaMeta(unsigned int id, float precioNoche, bool tarifaPorPersona)
		: m_id(id), m_precioNoche(precioNoche), m_tarifaPorPersona(tarifaPorPersona) {}

	unsigned int getId() const { return m_id; }
	float getPrecioNoche() const { return m_precioNoche; }
	bool getTarifaPorPersona() const { return m_tarifaPorPersona; }

	void setId(unsigned int id) { m_id = id; }
	void setPrecioNoche(float precioNoche) { m_precioNoche = precioNoche; }
	void setTarifaPorPersona(bool tarifaPorPersona) { m_tarifaPorPersona = tarifaPorPersona; }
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