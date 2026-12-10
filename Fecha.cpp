#include "Fecha.h"
#include <cstdio>
#include <ctime>

Fecha::Fecha() : dia(0), mes(0), anio(0) {}

Fecha::Fecha(unsigned int dia, unsigned int mes, unsigned int anio)
	: dia(dia), mes(mes), anio(anio) {}

Fecha Fecha::Hoy() {
	std::time_t ahora = std::time(nullptr);
	std::tm* tm = std::localtime(&ahora);
	if (tm == nullptr) return Fecha();

	return Fecha(static_cast<unsigned int>(tm->tm_mday),
				 static_cast<unsigned int>(tm->tm_mon + 1),
				 static_cast<unsigned int>(tm->tm_year + 1900));
}

bool Fecha::esBisiesto() const {
	return (anio % 4 == 0 && anio % 100 != 0) || (anio % 400 == 0);
}

bool Fecha::esValida() const {
	if (anio == 0 || mes < 1 || mes > 12 || dia < 1) return false;

	unsigned int diasMes = 31;
	switch (mes) {
		case 4: case 6: case 9: case 11:
			diasMes = 30;
			break;
		case 2:
			diasMes = esBisiesto() ? 29 : 28;
			break;
		default:
			diasMes = 31;
	}

	return dia <= diasMes;
}

long Fecha::aDias() const {
	// Algoritmo de número serial de día (válido para comparar/restar fechas)
	int a = (14 - static_cast<int>(mes)) / 12;
	int y = static_cast<int>(anio) + 4800 - a;
	int m = static_cast<int>(mes) + 12 * a - 3;
	return static_cast<long>(dia) + (153 * m + 2) / 5 + 365L * y + y / 4 - y / 100 + y / 400 - 32045;
}

int Fecha::CalcularNochesHasta(const Fecha& checkOut) const {
	long diff = checkOut.aDias() - aDias();
	return diff > 0 ? static_cast<int>(diff) : 0;
}

Fecha Fecha::SumarDias(int dias) const {
	std::tm tm = {};
	tm.tm_mday = static_cast<int>(dia);
	tm.tm_mon = static_cast<int>(mes) - 1;
	tm.tm_year = static_cast<int>(anio) - 1900;
	tm.tm_hour = 12; // mediodia: evita problemas de cambio de horario
	tm.tm_isdst = -1;

	std::time_t tiempo = std::mktime(&tm);
	if (tiempo == static_cast<std::time_t>(-1)) return *this;

	tiempo += static_cast<std::time_t>(dias) * 24 * 60 * 60;

	std::tm* resultado = std::localtime(&tiempo);
	if (resultado == nullptr) return *this;

	return Fecha(static_cast<unsigned int>(resultado->tm_mday),
				 static_cast<unsigned int>(resultado->tm_mon + 1),
				 static_cast<unsigned int>(resultado->tm_year + 1900));
}

bool Fecha::esIgualA(const Fecha& otra) const {
	return dia == otra.dia && mes == otra.mes && anio == otra.anio;
}

bool Fecha::esAnteriorA(const Fecha& otra) const {
	return aDias() < otra.aDias();
}

bool Fecha::esPosteriorA(const Fecha& otra) const {
	return aDias() > otra.aDias();
}

bool Fecha::operator==(const Fecha& otra) const { return esIgualA(otra); }
bool Fecha::operator!=(const Fecha& otra) const { return !esIgualA(otra); }
bool Fecha::operator<(const Fecha& otra)  const { return esAnteriorA(otra); }
bool Fecha::operator<=(const Fecha& otra) const { return aDias() <= otra.aDias(); }
bool Fecha::operator>(const Fecha& otra)  const { return esPosteriorA(otra); }
bool Fecha::operator>=(const Fecha& otra) const { return aDias() >= otra.aDias(); }

bool Fecha::estaEnRango(const Fecha& desde, const Fecha& hasta) const {
	return *this >= desde && *this <= hasta;
}

std::string Fecha::toString() const {
	char buffer[11]; // dd/mm/aaaa + '\0'
	std::snprintf(buffer, sizeof(buffer), "%02u/%02u/%04u", dia, mes, anio);
	return std::string(buffer);
}

bool Fecha::rangosSolapados(const Fecha& in1, const Fecha& out1,
							const Fecha& in2, const Fecha& out2) {
	// Convención [checkIn, checkOut): el día de check-out queda libre
	return in1 < out2 && in2 < out1;
}
