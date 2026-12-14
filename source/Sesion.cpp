#include "Sesion.h"
#include <fstream>
#include <cstring>

class UsuarioRegistro {
private:
	char m_usuario[50];
	char m_clave[50];
	unsigned int m_nivel;

public:
	UsuarioRegistro() : m_nivel(0) {
		m_usuario[0] = '\0';
		m_clave[0] = '\0';
	}

	const char* getUsuario() const { return m_usuario; }
	const char* getClave() const { return m_clave; }
	unsigned int getNivel() const { return m_nivel; }

	void setUsuario(const char* u) { std::strncpy(m_usuario, u, 49); m_usuario[49] = '\0'; }
	void setClave(const char* c) { std::strncpy(m_clave, c, 49); m_clave[49] = '\0'; }
	void setNivel(unsigned int n) { m_nivel = n; }
};

static const char* RUTA_USUARIOS = "usuarios.dat";

Sesion::Sesion()
	: m_activa(false), m_nivel(NivelUsuario::Mantenimiento) {}

bool Sesion::estaIniciada() const {
	return m_activa;
}

NivelUsuario Sesion::getNivel() const {
	return m_nivel;
}

std::string Sesion::getUsuarioActual() const {
	return m_usuarioActual;
}

std::string Sesion::encriptarClave(const std::string& clave) {
	static const char* XOR_KEY = "HotelManager2026!";
	size_t keyLen = std::strlen(XOR_KEY);
	std::string resultado;
	resultado.reserve(clave.size());

	for (size_t i = 0; i < clave.size(); ++i) {
		resultado += static_cast<char>(clave[i] ^ XOR_KEY[i % keyLen]);
	}

	return resultado;
}

bool Sesion::cargarUsuariosPorDefecto() const {
	std::ofstream out(RUTA_USUARIOS, std::ios::binary | std::ios::trunc);
	if (!out) return false;

	UsuarioRegistro defaults[3];
	defaults[0].setUsuario("admin");
	defaults[0].setNivel(0);
	defaults[1].setUsuario("recepcion");
	defaults[1].setNivel(1);
	defaults[2].setUsuario("mantenimiento");
	defaults[2].setNivel(2);

	// Encriptar claves por defecto
	std::string claves[] = {"admin123", "rec123", "mant123"};
	for (int i = 0; i < 3; ++i) {
		std::string enc = encriptarClave(claves[i]);
		defaults[i].setClave(enc.c_str());
	}

	out.write(reinterpret_cast<const char*>(defaults), sizeof(defaults));
	return out.good();
}

bool Sesion::validarCredenciales(const std::string& usuario, const std::string& claveEncriptada) const {
	std::ifstream in(RUTA_USUARIOS, std::ios::binary);
	if (!in) {
		// Si no existe el archivo, crear usuarios por defecto y volver a intentar
		if (!cargarUsuariosPorDefecto()) return false;
		in.open(RUTA_USUARIOS, std::ios::binary);
		if (!in) return false;
	}

	UsuarioRegistro reg;
	while (in.read(reinterpret_cast<char*>(&reg), sizeof(reg))) {
		if (std::strcmp(reg.getUsuario(), usuario.c_str()) == 0 &&
		    std::strcmp(reg.getClave(), claveEncriptada.c_str()) == 0) {
			return true;
		}
	}
	return false;
}

bool Sesion::iniciarSesion(const std::string& usuario, const std::string& clave) {
	if (m_activa) return false;

	std::string claveEnc = encriptarClave(clave);
	if (!validarCredenciales(usuario, claveEnc)) return false;

	// Determinar nivel basado en el nombre de usuario
	// (simplificado: el nivel viene del archivo, pero aquí mapeamos por convenio)
	m_activa = true;
	m_usuarioActual = usuario;

	if (usuario == "admin") {
		m_nivel = NivelUsuario::Administrador;
	} else if (usuario == "recepcion") {
		m_nivel = NivelUsuario::Recepcionista;
	} else {
		m_nivel = NivelUsuario::Mantenimiento;
	}

	return true;
}

void Sesion::cerrarSesion() {
	m_activa = false;
	m_nivel = NivelUsuario::Mantenimiento;
	m_usuarioActual.clear();
}

bool Sesion::puedeGestionarHabitaciones() const {
	return m_activa && m_nivel == NivelUsuario::Administrador;
}

bool Sesion::puedeGestionarReservas() const {
	return m_activa && (m_nivel == NivelUsuario::Administrador || m_nivel == NivelUsuario::Recepcionista);
}

bool Sesion::puedeGestionarHuespedes() const {
	return m_activa && (m_nivel == NivelUsuario::Administrador || m_nivel == NivelUsuario::Recepcionista);
}

bool Sesion::puedeVerEstadisticas() const {
	return m_activa && (m_nivel == NivelUsuario::Administrador || m_nivel == NivelUsuario::Recepcionista);
}

bool Sesion::puedeSoloLeer() const {
	return m_activa;
}
