#ifndef HUESPED_H
#define HUESPED_H

#include <cstddef>
#include <string>

class Huesped {
public:
	static constexpr std::size_t LONGITUD_TEXTO = 40;

private:
	char m_Nombre[LONGITUD_TEXTO];
	char m_Apellido[LONGITUD_TEXTO];
	unsigned int m_dni;
	char m_CorreoElectronico[LONGITUD_TEXTO];

public:
	Huesped();
	Huesped(const std::string& nombre, const std::string& apellido,
	        unsigned int dni, const std::string& correo);

	const char* getNombre() const;
	const char* getApellido() const;
	unsigned int getDni() const;
	const char* getCorreoElectronico() const;

	bool setNombre(const std::string& nombre);
	bool setApellido(const std::string& apellido);
	bool setDni(unsigned int dni);
	bool setCorreoElectronico(const std::string& correo);
};

#endif
