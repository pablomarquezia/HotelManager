#ifndef SESION_H
#define SESION_H

#include <string>

enum class NivelUsuario {
	Administrador,
	Recepcionista,
	Mantenimiento
};

class Sesion {
public:
	Sesion();

	bool estaIniciada() const;
	NivelUsuario getNivel() const;
	std::string getUsuarioActual() const;

	bool iniciarSesion(const std::string& usuario, const std::string& clave);
	void cerrarSesion();

	bool puedeGestionarHabitaciones() const;
	bool puedeGestionarReservas() const;
	bool puedeGestionarHuespedes() const;
	bool puedeVerEstadisticas() const;
	bool puedeSoloLeer() const;

private:
	bool m_activa;
	NivelUsuario m_nivel;
	std::string m_usuarioActual;

	static std::string encriptarClave(const std::string& clave);
	bool cargarUsuariosPorDefecto() const;
	bool validarCredenciales(const std::string& usuario, const std::string& claveEncriptada) const;
};

#endif
