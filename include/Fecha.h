#ifndef FECHA_H
#define FECHA_H

#include <string>

class Fecha {
private:
	unsigned int m_dia;
	unsigned int m_mes;
	unsigned int m_anio;

public:
	Fecha();
	Fecha(unsigned int dia, unsigned int mes, unsigned int anio);

	unsigned int getDia() const;
	unsigned int getMes() const;
	unsigned int getAnio() const;

	void setDia(unsigned int dia);
	void setMes(unsigned int mes);
	void setAnio(unsigned int anio);

	// Fecha actual segun la hora local del sistema (sin depender de la GUI).
	static Fecha Hoy();

	bool esValida() const;
	bool esBisiesto() const;

	// Convierte la fecha a un número serial de día (sirve para comparar y restar)
	long aDias() const;

	// Noches entre check-in (this) y check-out (otra). Convención [checkIn, checkOut)
	int CalcularNochesHasta(const Fecha& checkOut) const;

	// Devuelve una fecha desplazada la cantidad de dias indicada.
	Fecha SumarDias(int dias) const;

	bool esIgualA(const Fecha& otra) const;
	bool esAnteriorA(const Fecha& otra) const;
	bool esPosteriorA(const Fecha& otra) const;

	bool operator==(const Fecha& otra) const;
	bool operator!=(const Fecha& otra) const;
	bool operator<(const Fecha& otra) const;
	bool operator<=(const Fecha& otra) const;
	bool operator>(const Fecha& otra) const;
	bool operator>=(const Fecha& otra) const;

	bool estaEnRango(const Fecha& desde, const Fecha& hasta) const;

	std::string toString() const; // dd/mm/aaaa

	// Solapamiento de rangos [in1,out1) y [in2,out2)
	static bool rangosSolapados(const Fecha& in1, const Fecha& out1,
								const Fecha& in2, const Fecha& out2);
};

#endif
