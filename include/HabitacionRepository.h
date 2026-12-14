#ifndef HABITACION_REPOSITORY_H
#define HABITACION_REPOSITORY_H

#include "Habitacion.h"
#include <vector>
#include <string>

class HabitacionRepository {
public:
	HabitacionRepository() = default;
	virtual ~HabitacionRepository() = default;

	bool Guardar(const std::vector<Habitacion*>& habitaciones, const std::string& ruta);
	bool Cargar(std::vector<Habitacion*>& habitaciones, const std::string& ruta);

private:
	static void EscribirHabitacion(std::ofstream& out, const Habitacion* h);
	static Habitacion* LeerHabitacion(std::ifstream& in);
};

#endif