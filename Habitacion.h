#ifndef HABITACION_H
#define HABITACION_H

enum class TipoHabitacion { Estandar, Suite, Compartida };

class Habitacion {
public:
	Habitacion();
	Habitacion(unsigned int numero, unsigned int piso, unsigned int capacidad, float precio, bool disponible = true);
	virtual float CalcularTarifa(unsigned int noches, unsigned int cantHuespedes) const;
	virtual TipoHabitacion Tipo() const;
	unsigned int getNumero() const;
	unsigned int getPiso() const;
	unsigned int getCapacidad() const;
	float getPrecio() const;
	bool getDisponibilidad() const;
	void Disponibilidad(bool disponibilidad);
	virtual ~Habitacion() = default;
protected:
	unsigned int m_numero;
	unsigned int m_piso;
	unsigned int m_capacidad;
	bool m_disponible;
	float m_precio;
};

#endif

