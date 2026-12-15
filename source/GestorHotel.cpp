#include "GestorHotel.h"
#include "HabitacionSuite.h"
#include "HabitacionCompartida.h"
#include "FechaHora.h"
#include <algorithm>
#include <cmath>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <set>

namespace {

bool CoincideFiltro(const Habitacion* h, FiltroTipoHabitacion filtro) {
	if (h == nullptr) return false;

	switch (filtro) {
		case FiltroTipoHabitacion::Estandar:   return h->Tipo() == TipoHabitacion::Estandar;
		case FiltroTipoHabitacion::Suite:      return h->Tipo() == TipoHabitacion::Suite;
		case FiltroTipoHabitacion::Compartida: return h->Tipo() == TipoHabitacion::Compartida;
		case FiltroTipoHabitacion::Todas:
		default:                               return true;
	}
}

} // namespace

GestorHotel::GestorHotel()
	: m_siguiente_id_reserva(1), m_siguiente_id_pago(1) {}

GestorHotel::~GestorHotel() {
	for (Habitacion* h : m_habitaciones) {
		delete h;
	}
	m_habitaciones.clear();
}

Habitacion* GestorHotel::BuscarHabitacion(unsigned int numero) const {
	for (Habitacion* h : m_habitaciones) {
		if (h->getNumero() == numero) {
			return h;
		}
	}
	return nullptr;
}

ResultadoOperacion GestorHotel::validarHuesped(const Huesped& h) const {
	if (h.getDni() == 0) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Nombre y apellido obligatorios. Los setters ya garantizan el tamano.
	if (h.getNombre()[0] == '\0' || h.getApellido()[0] == '\0') {
		return ResultadoOperacion::DatosInvalidos;
	}

	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::validarHabitacion(const Habitacion* h) const {
	if (h == nullptr) {
		return ResultadoOperacion::DatosInvalidos;
	}
	if (h->getNumero() == 0) {
		return ResultadoOperacion::DatosInvalidos;
	}
	if (h->getCapacidad() == 0) {
		return ResultadoOperacion::DatosInvalidos;
	}
	if (h->getPrecio() <= 0.0f) {
		return ResultadoOperacion::DatosInvalidos;
	}

	if (h->Tipo() == TipoHabitacion::Suite) {
		const HabitacionSuite* hs = dynamic_cast<const HabitacionSuite*>(h);
		if (hs != nullptr && hs->getServicioPremium() && hs->getInteresServicio() < 0.0f) {
			return ResultadoOperacion::DatosInvalidos;
		}
	}

	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::validarReserva(const Reserva& r) const {
	Habitacion* h = BuscarHabitacion(r.getNumeroHabitacion());
	if (h == nullptr) {
		return ResultadoOperacion::NoExiste;
	}

	if (BuscarHuesped(r.getDniResponsable()) == nullptr) {
		return ResultadoOperacion::NoExiste;
	}

	if (r.getCantidadHuespedes() == 0 || r.getCantidadHuespedes() > h->getCapacidad()) {
		return ResultadoOperacion::DatosInvalidos;
	}

	Fecha checkIn = r.getFechaInicio();
	Fecha checkOut = r.getFechaSalida();
	if (!checkIn.esValida() || !checkOut.esValida() || !(checkOut > checkIn)) {
		return ResultadoOperacion::DatosInvalidos;
	}

	if (!HabitacionDisponibleEnRango(r.getNumeroHabitacion(), checkIn, checkOut,
	                                 r.getCantidadHuespedes())) {
		return ResultadoOperacion::DatosInvalidos;
	}

	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::AgregarHabitacion(Habitacion* h) {
	if (h == nullptr) {
		return ResultadoOperacion::DatosInvalidos;
	}

	ResultadoOperacion validacion = validarHabitacion(h);
	if (validacion != ResultadoOperacion::Correcto) {
		return validacion;
	}

	if (BuscarHabitacion(h->getNumero()) != nullptr) {
		return ResultadoOperacion::YaExiste;
	}
	
	m_habitaciones.push_back(h);
	GuardarHabitaciones();
	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::AgregarHuesped(const Huesped& h) {
	ResultadoOperacion validacion = validarHuesped(h);
	if (validacion != ResultadoOperacion::Correcto) {
		return validacion;
	}

	if (BuscarHuesped(h.getDni()) != nullptr) {
		return ResultadoOperacion::YaExiste;
	}

	m_huespedes.push_back(h);
	GuardarHuespedes();
	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::AgregarReserva(const Reserva& r) {
	ResultadoOperacion validacion = validarReserva(r);
	if (validacion != ResultadoOperacion::Correcto) {
		return validacion;
	}

	Reserva nueva = r;
	AsignarIdYPrecio(nueva);
	m_reservas.push_back(nueva);
	RelinkearReservas();
	GuardarReservas();
	return ResultadoOperacion::Correcto;
}

const vector<Habitacion*>& GestorHotel::getHabitaciones() const {
	return m_habitaciones;
}

const vector<Huesped>& GestorHotel::getHuespedes() const {
	return m_huespedes;
}

const vector<Reserva>& GestorHotel::getReservas() const {
	return m_reservas;
}

const vector<Estadia>& GestorHotel::getEstadias() const {
	return m_estadias;
}

const vector<Pago>& GestorHotel::getPagos() const {
	return m_pagos;
}

const Reserva* GestorHotel::BuscarReservaPorId(unsigned int idReserva) const {
	for (const Reserva& r : m_reservas) {
		if (r.getIdReserva() == idReserva) return &r;
	}
	return nullptr;
}

Reserva* GestorHotel::BuscarReservaPorId(unsigned int idReserva) {
	for (Reserva& r : m_reservas) {
		if (r.getIdReserva() == idReserva) return &r;
	}
	return nullptr;
}

const Estadia* GestorHotel::BuscarEstadiaPorReserva(unsigned int idReserva) const {
	for (const Estadia& e : m_estadias) {
		if (e.getIdReserva() == idReserva) return &e;
	}
	return nullptr;
}

Estadia* GestorHotel::BuscarEstadiaPorReservaMutable(unsigned int idReserva) {
	for (Estadia& e : m_estadias) {
		if (e.getIdReserva() == idReserva) return &e;
	}
	return nullptr;
}

bool GestorHotel::ReservaTieneDatosAsociados(unsigned int idReserva) const {
	for (const Estadia& e : m_estadias) {
		if (e.getIdReserva() == idReserva) return true;
	}
	for (const Pago& p : m_pagos) {
		if (p.getIdReserva() == idReserva) return true;
	}
	return false;
}

float GestorHotel::TotalPagadoReserva(unsigned int idReserva) const {
	float total = 0.0f;
	for (const Pago& p : m_pagos) {
		if (p.getIdReserva() != idReserva) continue;
		if (p.getTipo() == TipoPago::Devolucion) {
			total -= p.getMonto();
		} else {
			total += p.getMonto();
		}
	}
	return total;
}

float GestorHotel::SaldoPendienteReserva(unsigned int idReserva) const {
	const Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return 0.0f;
	return r->CalcularTotal() - TotalPagadoReserva(idReserva);
}

float GestorHotel::SaldoPendienteReserva(unsigned int idReserva,
                                         const FechaHora& ahora) const {
	return SaldoPendienteReserva(idReserva) +
	       CalcularCargosExtraPendientes(idReserva, ahora);
}

void GestorHotel::AsignarIdYPrecio(Reserva& reserva) {
	if (reserva.getIdReserva() == 0) {
		reserva.setIdReserva(m_siguiente_id_reserva++);
	}

	if (reserva.getPrecioNoche() > 0.0f) return;

	Habitacion* h = BuscarHabitacion(reserva.getNumeroHabitacion());
	if (h == nullptr) return;

	bool porPersona = (h->Tipo() == TipoHabitacion::Compartida);
	reserva.setPrecioSnapshot(h->CalcularTarifa(1, 1), porPersona);
}

void GestorHotel::RelinkearReservas() { // Guardo la direccion correcta de habitacion en el vector de reservas
	for (Reserva& r : m_reservas) {
		Habitacion* h = BuscarHabitacion(r.getNumeroHabitacion());
		r.setHabitacion(h);
	}
}

ResultadoOperacion GestorHotel::ModificarHabitacion(unsigned int numero, Habitacion* nueva) {
	if (nueva == nullptr || nueva->getNumero() != numero) {
		return ResultadoOperacion::DatosInvalidos;
	}

	ResultadoOperacion validacion = validarHabitacion(nueva);
	if (validacion != ResultadoOperacion::Correcto) {
		return validacion;
	}

	// No permitir una capacidad menor a la ocupaci�n m�xima simult�nea.
	// En compartidas puede haber varias reservas superpuestas en la misma noche.
	if (nueva->getCapacidad() < HabitacionOcupacionMaximaPorNoche(numero)) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Si la habitaci�n deja de ser compartida no puede quedar con reservas
	// superpuestas: una est�ndar o suite solo admite una reserva por noche.
	if (nueva->Tipo() != TipoHabitacion::Compartida &&
	    HabitacionTieneReservasSolapadas(numero)) {
		return ResultadoOperacion::DatosInvalidos;
	}

	for (size_t i = 0; i < m_habitaciones.size(); ++i) {
		if (m_habitaciones[i]->getNumero() == numero) {
			delete m_habitaciones[i];
			m_habitaciones[i] = nueva;
			RelinkearReservas();
			GuardarHabitaciones();
			return ResultadoOperacion::Correcto;
		}
	}

	return ResultadoOperacion::NoExiste;
}

ResultadoOperacion GestorHotel::EliminarHabitacion(unsigned int numero) {
	if (HabitacionTieneReservas(numero)) {
		return ResultadoOperacion::TieneReservas;
	}

	for (size_t i = 0; i < m_habitaciones.size(); ++i) {
		if (m_habitaciones[i]->getNumero() == numero) {
			delete m_habitaciones[i];
			m_habitaciones.erase(m_habitaciones.begin() + i);
			GuardarHabitaciones();
			return ResultadoOperacion::Correcto;
		}
	}

	return ResultadoOperacion::NoExiste;
}

bool GestorHotel::HabitacionTieneReservas(unsigned int numero) const {
	for (const Reserva& r : m_reservas) {
		if (r.getNumeroHabitacion() == numero) return true;
	}
	return false;
}

unsigned int GestorHotel::HabitacionCapacidadLibreEnRango(unsigned int numero,
                                                          const Fecha& checkIn,
                                                          const Fecha& checkOut) const {
	Habitacion* h = BuscarHabitacion(numero);
	if (h == nullptr || !h->getDisponibilidad()) return 0;
	if (!checkIn.esValida() || !checkOut.esValida() || !(checkIn < checkOut)) return 0;

	unsigned int capacidad = h->getCapacidad();
	if (capacidad == 0) return 0;

	if (h->Tipo() != TipoHabitacion::Compartida) {
		// Est�ndar y suite son exclusivas: cualquier reserva superpuesta bloquea.
		for (const Reserva& r : m_reservas) {
			if (r.getNumeroHabitacion() == numero &&
			    Fecha::rangosSolapados(r.getFechaInicio(), r.getFechaSalida(),
			                           checkIn, checkOut)) {
				return 0;
			}
		}
		return capacidad;
	}

	// Compartida: la disponibilidad se calcula por noche. La capacidad libre
	// del rango es la menor cantidad de plazas libres entre todas sus noches.
	unsigned int libreMinima = capacidad;
	Fecha fecha = checkIn;
	while (fecha < checkOut) {
		unsigned int ocupados = 0;
		for (const Reserva& r : m_reservas) {
			if (r.getNumeroHabitacion() == numero &&
			    r.getFechaInicio() <= fecha && fecha < r.getFechaSalida()) {
				ocupados += r.getCantidadHuespedes();
			}
		}

		unsigned int libre = (ocupados >= capacidad) ? 0 : capacidad - ocupados;
		if (libre < libreMinima) libreMinima = libre;
		if (libreMinima == 0) break;

		Fecha siguiente = fecha.SumarDias(1);
		if (siguiente == fecha) break; // evita un bucle si la fecha no avanza
		fecha = siguiente;
	}

	return libreMinima;
}

bool GestorHotel::HabitacionDisponibleEnRango(unsigned int numero,
                                               const Fecha& checkIn,
                                               const Fecha& checkOut,
                                               unsigned int cantidadHuespedes) const {
	if (cantidadHuespedes == 0) return false;
	return HabitacionCapacidadLibreEnRango(numero, checkIn, checkOut) >= cantidadHuespedes;
}

bool GestorHotel::HabitacionDisponibleHoy(unsigned int numero, const Fecha& hoy,
                                          unsigned int cantidadHuespedes) const {
	if (!hoy.esValida()) return false;
	return HabitacionDisponibleEnRango(numero, hoy, hoy.SumarDias(1), cantidadHuespedes);
}

unsigned int GestorHotel::HabitacionOcupacionMaximaPorNoche(unsigned int numero) const {
	unsigned int maxima = 0;

	// La ocupaci�n solo cambia en las fechas de entrada; alcanza con evaluar
	// cada entrada para encontrar el pico de ocupaci�n simult�nea.
	for (const Reserva& r : m_reservas) {
		if (r.getNumeroHabitacion() != numero) continue;

		const Fecha& fecha = r.getFechaInicio();
		unsigned int ocupados = 0;
		for (const Reserva& q : m_reservas) {
			if (q.getNumeroHabitacion() == numero &&
			    q.getFechaInicio() <= fecha && fecha < q.getFechaSalida()) {
				ocupados += q.getCantidadHuespedes();
			}
		}
		maxima = std::max(maxima, ocupados);
	}

	return maxima;
}

bool GestorHotel::HabitacionTieneReservasSolapadas(unsigned int numero) const {
	for (size_t i = 0; i < m_reservas.size(); ++i) {
		if (m_reservas[i].getNumeroHabitacion() != numero) continue;

		for (size_t j = i + 1; j < m_reservas.size(); ++j) {
			if (m_reservas[j].getNumeroHabitacion() != numero) continue;
			if (Fecha::rangosSolapados(m_reservas[i].getFechaInicio(),
			                           m_reservas[i].getFechaSalida(),
			                           m_reservas[j].getFechaInicio(),
			                           m_reservas[j].getFechaSalida())) {
				return true;
			}
		}
	}
	return false;
}

ResumenEstadisticas GestorHotel::CalcularResumen(FiltroTipoHabitacion filtro,
                                                   const Fecha& hoy) const {
	ResumenEstadisticas resumen;

	for (Habitacion* h : m_habitaciones) {
		if (!CoincideFiltro(h, filtro)) continue;
		resumen.setTotal(resumen.getTotal() + 1);
		if (HabitacionDisponibleHoy(h->getNumero(), hoy)) {
			resumen.setDisponibles(resumen.getDisponibles() + 1);
		}
	}

	for (const Reserva& r : m_reservas) {
		Habitacion* h = BuscarHabitacion(r.getNumeroHabitacion());
		if (!CoincideFiltro(h, filtro)) continue;
		resumen.setReservas(resumen.getReservas() + 1);
		// Ingresos estimados: reservas en curso o futuras.
		if (r.getFechaSalida() > hoy) {
			resumen.setIngresos(resumen.getIngresos() + r.CalcularTotal());
		}

		float pagado = TotalPagadoReserva(r.getIdReserva());
		resumen.setIngresosCobrados(resumen.getIngresosCobrados() + pagado);
		float saldo = r.CalcularTotal() - pagado;
		if (saldo > 0.0f) resumen.setSaldoPendiente(resumen.getSaldoPendiente() + saldo);
		FechaHora ahora = FechaHora::DesdeFecha(hoy);
		ahora.setHora(23); ahora.setMinuto(59);
		resumen.setSaldoPendiente(resumen.getSaldoPendiente() + CalcularCargosExtraPendientes(r.getIdReserva(), ahora));
	}

	// Pagos retenidos de reservas dadas de baja por no-show: la reserva ya no
	// existe, pero el importe cobrado no se reintegra.
	if (filtro == FiltroTipoHabitacion::Todas) {
		for (const Pago& p : m_pagos) {
			if (BuscarReservaPorId(p.getIdReserva()) != nullptr) continue;
			if (p.getTipo() == TipoPago::Devolucion) {
				resumen.setIngresosCobrados(resumen.getIngresosCobrados() - p.getMonto());
			} else {
				resumen.setIngresosCobrados(resumen.getIngresosCobrados() + p.getMonto());
			}
		}
		if (resumen.getIngresosCobrados() < 0.0f) resumen.setIngresosCobrados(0.0f);
	}

	for (const Estadia& e : m_estadias) {
		Habitacion* h = BuscarHabitacion(e.getNumeroHabitacion());
		if (!CoincideFiltro(h, filtro)) continue;

		bool activa = (e.getEstado() == EstadoEstadia::EnCurso) &&
		              e.getFechaCheckIn().esValida() &&
		              e.getFechaCheckIn() <= hoy &&
		              (!e.getFechaCheckOut().esValida() || hoy < e.getFechaCheckOut());
		if (activa) {
			resumen.setEstadiasActivas(resumen.getEstadiasActivas() + 1);
			resumen.setHuespedesHospedados(resumen.getHuespedesHospedados() + e.getCantidadHuespedes());
		}
	}

	return resumen;
}

//Esta funcion se implemento mejor con una sobrecarga en el bloque que le sigue
const Huesped* GestorHotel::BuscarHuesped(unsigned int dni) const {
	for (const Huesped& h : m_huespedes) {
		if (h.getDni() == dni) return &h;
	}
	return nullptr;
}

const Huesped* GestorHotel::BuscarHuesped(const std::string& dniBuscado) const {
	if (dniBuscado.empty()) return nullptr;
	
	const Huesped* primerParcial = nullptr;
	
	for (const Huesped& h : m_huespedes) {
		std::string dniStr = std::to_string(h.getDni());
		
		// 1. Prioridad maxima: coincidencia exacta
		if (dniStr == dniBuscado) {
			return &h;
		}
		
		// 2. Segunda prioridad: primera ocurrencia en el orden del vector
		// rfind(dniBuscado, 0) == 0 verifica que EMPIECE con dniBuscado (prefijo).
		if (primerParcial == nullptr && dniStr.rfind(dniBuscado, 0) == 0) {
			primerParcial = &h;
		}
	}
	
	return primerParcial;
}

ResultadoOperacion GestorHotel::ModificarHuesped(unsigned int dni, const Huesped& datos) {
	if (BuscarHuesped(dni) == nullptr) {
		return ResultadoOperacion::NoExiste;
	}

	if (datos.getDni() != dni) {
		return ResultadoOperacion::DatosInvalidos;
	}

	ResultadoOperacion validacion = validarHuesped(datos);
	if (validacion != ResultadoOperacion::Correcto) {
		return validacion;
	}

	for (Huesped& h : m_huespedes) {
		if (h.getDni() == dni) {
			h = datos;
			GuardarHuespedes();
			return ResultadoOperacion::Correcto;
		}
	}
	return ResultadoOperacion::NoExiste;
}

ResultadoOperacion GestorHotel::EliminarHuesped(unsigned int dni) {
	if (BuscarHuesped(dni) == nullptr) {
		return ResultadoOperacion::NoExiste;
	}

	if (HuespedTieneReservas(dni)) {
		return ResultadoOperacion::TieneReservas;
	}

	if (HuespedTieneEstadias(dni)) {
		return ResultadoOperacion::TieneDatosAsociados;
	}

	for (size_t i = 0; i < m_huespedes.size(); ++i) {
		if (m_huespedes[i].getDni() == dni) {
			m_huespedes.erase(m_huespedes.begin() + i);
			GuardarHuespedes();
			return ResultadoOperacion::Correcto;
		}
	}

	return ResultadoOperacion::NoExiste;
}

bool GestorHotel::HuespedTieneReservas(unsigned int dni) const {
	for (const Reserva& r : m_reservas) {
		if (r.getDniResponsable() == dni) return true;
	}
	return false;
}

bool GestorHotel::HuespedTieneEstadias(unsigned int dni) const {
	const Huesped* huesped = BuscarHuesped(dni);
	string nombreCompleto;
	if (huesped != nullptr) {
		nombreCompleto = string(huesped->getNombre()) + " " + string(huesped->getApellido());
	}

	for (const Estadia& e : m_estadias) {
		for (unsigned int dniEstadia : e.getDnisHuespedes()) {
			if (dniEstadia == dni) return true;
		}

		// Compatibilidad con estadias antiguas, que solo guardaban nombres.
		if (e.getDnisHuespedes().empty() && !nombreCompleto.empty()) {
			for (const string& nombre : e.getNombresHuespedes()) {
				if (nombre == nombreCompleto) return true;
			}
		}
	}
	return false;
}

ResultadoOperacion GestorHotel::EliminarReserva(size_t indice) {
	if (indice >= m_reservas.size()) {
		return ResultadoOperacion::NoExiste;
	}

	if (ReservaTieneDatosAsociados(m_reservas[indice].getIdReserva())) {
		return ResultadoOperacion::TieneDatosAsociados;
	}

	m_reservas.erase(m_reservas.begin() + indice);
	GuardarReservas();
	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::EliminarReservaNoShow(unsigned int idReserva) {
	for (size_t i = 0; i < m_reservas.size(); ++i) {
		if (m_reservas[i].getIdReserva() != idReserva) continue;

		// Una reserva con estadia ya no es un no-show.
		if (BuscarEstadiaPorReserva(idReserva) != nullptr) {
			return ResultadoOperacion::TieneDatosAsociados;
		}

		// Se elimina la reserva, pero se conservan los pagos registrados:
		// el cliente pierde el dinero abonado y la habitacion queda libre.
		m_reservas.erase(m_reservas.begin() + i);
		GuardarReservas();
		return ResultadoOperacion::Correcto;
	}

	return ResultadoOperacion::NoExiste;
}

ResultadoOperacion GestorHotel::RegistrarCheckIn(unsigned int idReserva,
                                                   const FechaHora& fechaHora,
                                                   const vector<Huesped>& huespedes,
                                                   const string& usuario) {
	Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return ResultadoOperacion::NoExiste;

	if (BuscarEstadiaPorReserva(idReserva) != nullptr) {
		return ResultadoOperacion::YaExiste;
	}

	Habitacion* h = BuscarHabitacion(r->getNumeroHabitacion());
	if (h == nullptr) return ResultadoOperacion::NoExiste;

	if (!fechaHora.getFecha().esValida()) return ResultadoOperacion::DatosInvalidos;
	if (fechaHora.getFecha() < r->getFechaInicio() || fechaHora.getFecha() >= r->getFechaSalida()) {
		return ResultadoOperacion::DatosInvalidos;
	}

	unsigned int cantidad = r->getCantidadHuespedes();
	if (huespedes.size() != cantidad) return ResultadoOperacion::DatosInvalidos;
	if (cantidad == 0 || cantidad > h->getCapacidad()) {
		return ResultadoOperacion::DatosInvalidos;
	}

	std::set<unsigned int> dnis;
	for (const Huesped& hu : huespedes) {
		if (validarHuesped(hu) != ResultadoOperacion::Correcto) {
			return ResultadoOperacion::DatosInvalidos;
		}
		if (!dnis.insert(hu.getDni()).second) {
			return ResultadoOperacion::DatosInvalidos;
		}
	}

	// D2: Recargo por check-in temprano (antes de las 10:00)
	if (fechaHora.getHora() < 10) {
		float precioNoche = r->getPrecioNoche();
		if (precioNoche > 0.0f) {
			Pago p(idReserva, fechaHora.getFecha(), precioNoche, MetodoPago::Efectivo, TipoPago::Saldo,
			       usuario, "Recargo por check-in temprano (antes de las 10:00)");
			p.setId(m_siguiente_id_pago++);
			m_pagos.push_back(p);
		}
	}

	// Toda persona hospedada queda registrada como cliente. Si ya existia,
	// se actualizan sus datos con los proporcionados en el check-in.
	for (const Huesped& hu : huespedes) {
		bool encontrado = false;
		for (Huesped& registrado : m_huespedes) {
			if (registrado.getDni() == hu.getDni()) {
				Huesped actualizado = hu;
				// Si en el check-in no se proporciono correo, conservar el existente.
				if (actualizado.getCorreoElectronico()[0] == '\0') {
					actualizado.setCorreoElectronico(
						std::string(registrado.getCorreoElectronico()));
				}
				registrado = actualizado;
				encontrado = true;
				break;
			}
		}
		if (!encontrado) {
			m_huespedes.push_back(hu);
		}
	}

	vector<string> nombres;
	vector<unsigned int> dnisHuespedes;
	for (const Huesped& hu : huespedes) {
		string nombre = hu.getNombre();
		string apellido = hu.getApellido();
		nombres.push_back(nombre + " " + apellido);
		dnisHuespedes.push_back(hu.getDni());
	}

	Estadia estadia(idReserva, r->getNumeroHabitacion(), fechaHora.getFecha(),
	                cantidad, nombres, usuario);
	for (unsigned int dni : dnisHuespedes) {
		estadia.agregarDni(dni);
	}
	m_estadias.push_back(estadia);
	GuardarHuespedes();
	GuardarPagos();
	GuardarEstadias();
	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::RegistrarCheckOut(unsigned int idReserva,
                                                    const Fecha& fecha,
                                                    const string& usuario) {
	Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return ResultadoOperacion::NoExiste;
	if (!fecha.esValida()) return ResultadoOperacion::DatosInvalidos;

	// T1.3: Validaci�n de saldo pendiente antes del check-out
	const float EPS = 0.005f;
	if (SaldoPendienteReserva(idReserva) > EPS) {
		return ResultadoOperacion::DatosInvalidos;
	}

	Estadia* e = BuscarEstadiaPorReservaMutable(idReserva);
	if (e != nullptr) {
		if (e->getEstado() == EstadoEstadia::Finalizada) {
			return ResultadoOperacion::YaExiste;
		}
		if (e->getEstado() != EstadoEstadia::EnCurso) {
			return ResultadoOperacion::DatosInvalidos;
		}
		if (!(fecha > e->getFechaCheckIn())) {
			return ResultadoOperacion::DatosInvalidos;
		}

		// D3: Cargo por noches extra (late check-out)
		Fecha fechaSalidaProg = r->getFechaSalida();
		if (fecha > fechaSalidaProg) {
			int nochesExtra = fechaSalidaProg.CalcularNochesHasta(fecha);
			// El cargo extra queda pendiente: se calcula desde la fecha efectiva
			// y se cobra con "Pagar". No se registra como pago.
			(void)nochesExtra;
		}

		// T1.2: Prorrateo por check-out temprano
		// Calcular noches efectivas (m�nimo 1)
		int nochesEfectivas = e->getFechaCheckIn().CalcularNochesHasta(fecha);
		if (nochesEfectivas < 1) nochesEfectivas = 1;

		// Calcular monto prorrateado
		float precioNoche = r->getPrecioNoche();
		bool tarifaPorPersona = r->getTarifaPorPersona();
		float montoProrrateado = 0.0f;
		
		if (tarifaPorPersona) {
			// Habitaci�n compartida: precio por persona por noche
			montoProrrateado = precioNoche * nochesEfectivas * r->getCantidadHuespedes();
		} else {
			// Habitaci�n est�ndar/suite: precio por habitaci�n por noche
			montoProrrateado = precioNoche * nochesEfectivas;
		}

		// Comparar con lo ya pagado
		float pagado = TotalPagadoReserva(idReserva);
		
		if (pagado > montoProrrateado + EPS) {
			// Hay excedente: registrar devoluci�n
			float devolucion = pagado - montoProrrateado;
			Pago p(idReserva, fecha, devolucion, MetodoPago::Efectivo, TipoPago::Devolucion,
			       usuario, "Devoluci�n por check-out temprano (noches no usadas)");
			p.setId(m_siguiente_id_pago++);
			m_pagos.push_back(p);
		} else if (pagado + EPS < montoProrrateado) {
			// Queda saldo pendiente (se permitir� check-out pero quedar� deuda)
			// No se bloquea aqu� porque ya validamos SaldoPendienteReserva == 0 al inicio
			// El saldo pendiente se recalcular� en SaldoPendienteReserva()
		}

		e->setFechaCheckOut(fecha);
		e->setEstado(EstadoEstadia::Finalizada);
		e->setUsuarioCheckOut(usuario);
		GuardarEstadias();
		GuardarPagos();
		return ResultadoOperacion::Correcto;
	}

	// Check-out sin check-in previo: se registra con la fecha de entrada de la
	// reserva para conservar la trazabilidad. La salida debe ser posterior.
	Fecha checkIn = r->getFechaInicio();
	if (!checkIn.esValida() || !(fecha > checkIn)) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// D3: Cargo por noches extra (late check-out) para check-out sin check-in previo
	Fecha fechaSalidaProg = r->getFechaSalida();
	if (fecha > fechaSalidaProg) {
		int nochesExtra = fechaSalidaProg.CalcularNochesHasta(fecha);
		// El cargo extra queda pendiente: se calcula desde la fecha efectiva
		// y se cobra con "Pagar". No se registra como pago.
		(void)nochesExtra;
	}

	Habitacion* h = BuscarHabitacion(r->getNumeroHabitacion());
	if (h == nullptr) return ResultadoOperacion::NoExiste;

	vector<string> nombres;
	const Huesped* responsable = BuscarHuesped(r->getDniResponsable());
	if (responsable != nullptr) {
		nombres.push_back(string(responsable->getNombre()) + " " + string(responsable->getApellido()));
	}

	Estadia nueva(idReserva, r->getNumeroHabitacion(), checkIn,
	              r->getCantidadHuespedes(), nombres, usuario);
	nueva.agregarDni(r->getDniResponsable());
	nueva.setFechaCheckOut(fecha);
	nueva.setEstado(EstadoEstadia::Finalizada);
	nueva.setUsuarioCheckOut(usuario);
	nueva.setObservaciones("Check-out sin check-in previo");
	m_estadias.push_back(nueva);
	GuardarEstadias();
	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::RegistrarPago(unsigned int idReserva, float monto,
                                               MetodoPago metodo,
                                               const FechaHora& fechaHora,
                                               const string& usuario,
                                               const string& observaciones) {
	Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return ResultadoOperacion::NoExiste;
	const Fecha& fecha = fechaHora.getFecha();
	if (!fechaHora.esValida() || monto == 0.0f || !std::isfinite(monto)) {
		return ResultadoOperacion::DatosInvalidos;
	}

	const float EPS = 0.005f;
	TipoPago tipo = TipoPago::Saldo;
	float montoAbs = monto;

	if (monto < 0.0f) {
		montoAbs = -monto;
		float pagado = TotalPagadoReserva(idReserva);
		if (montoAbs > pagado + EPS) return ResultadoOperacion::DatosInvalidos;
		tipo = TipoPago::Devolucion;
	} else {
		// Incluye los cargos por noches extra ya calculados por la interfaz.
		float pendiente = SaldoPendienteReserva(idReserva, fechaHora);
		if (pendiente <= EPS || monto > pendiente + EPS) {
			return ResultadoOperacion::DatosInvalidos;
		}
		tipo = (TotalPagadoReserva(idReserva) <= EPS)
			? TipoPago::Sena : TipoPago::Saldo;
	}

	Pago p(idReserva, fecha, montoAbs, metodo, tipo, usuario, observaciones);
	p.setId(m_siguiente_id_pago++);
	m_pagos.push_back(p);
	GuardarPagos();
	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::ModificarReserva(size_t indice, const Fecha& nuevaSalida,
                                                   unsigned int nuevaCantidadHuespedes) {
	if (indice >= m_reservas.size()) {
		return ResultadoOperacion::NoExiste;
	}

	Reserva original = m_reservas[indice];
	Habitacion* habitacion = BuscarHabitacion(original.getNumeroHabitacion());
	if (habitacion == nullptr) {
		return ResultadoOperacion::NoExiste;
	}

	if (!nuevaSalida.esValida() || !(nuevaSalida > original.getFechaInicio())) {
		return ResultadoOperacion::DatosInvalidos;
	}
	if (nuevaCantidadHuespedes == 0 ||
	    nuevaCantidadHuespedes > habitacion->getCapacidad()) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Solo una extensi�n o un aumento de hu�spedes puede entrar en conflicto
	// con otras reservas. Para validarlo, se quita temporalmente la reserva
	// propia del vector: as� no se cuenta a s� misma en la ocupaci�n de
	// habitaciones compartidas.
	bool extiende = nuevaSalida > original.getFechaSalida();
	bool sumaHuespedes = nuevaCantidadHuespedes > original.getCantidadHuespedes();
	if (extiende || sumaHuespedes) {
		m_reservas.erase(m_reservas.begin() + indice);

		bool disponible = HabitacionDisponibleEnRango(
			original.getNumeroHabitacion(), original.getFechaInicio(), nuevaSalida,
			nuevaCantidadHuespedes);

		m_reservas.insert(m_reservas.begin() + indice, original);

		if (!disponible) {
			return ResultadoOperacion::DatosInvalidos;
		}
	}

	m_reservas[indice].setFechaSalida(nuevaSalida);
	m_reservas[indice].setCantidadHuespedes(nuevaCantidadHuespedes);
	GuardarReservas();
	return ResultadoOperacion::Correcto;
}

ResultadoOperacion GestorHotel::ModificarReservaSalida(size_t indice, const Fecha& nuevaSalida) {
	if (indice >= m_reservas.size()) {
		return ResultadoOperacion::NoExiste;
	}

	return ModificarReserva(indice, nuevaSalida,
	                        m_reservas[indice].getCantidadHuespedes());
}

std::vector<size_t> GestorHotel::BuscarReservasPorGrupo(unsigned int grupo) const {
	std::vector<size_t> indices;
	if (grupo == 0) return indices;
	for (size_t i = 0; i < m_reservas.size(); ++i) {
		if (m_reservas[i].getGrupoReserva() == grupo) {
			indices.push_back(i);
		}
	}
	return indices;
}

std::vector<unsigned int> GestorHotel::ReservasParaAvisoVencimiento(const FechaHora& ahora) const {
	std::vector<unsigned int> ids;
	for (const Reserva& r : m_reservas) {
		if (r.getFechaInicio() != ahora.getFecha()) continue;
		if (ahora.getHora() < 12 || ahora.getHora() >= 15) continue;
		if (BuscarEstadiaPorReserva(r.getIdReserva()) != nullptr) continue;
		ids.push_back(r.getIdReserva());
	}
	return ids;
}

std::vector<unsigned int> GestorHotel::ReservasParaBajaPorVencimiento(const FechaHora& ahora) const {
	std::vector<unsigned int> ids;
	for (const Reserva& r : m_reservas) {
		if (r.getFechaInicio() != ahora.getFecha()) continue;
		if (ahora.getHora() < 15) continue;
		if (BuscarEstadiaPorReserva(r.getIdReserva()) != nullptr) continue;
		ids.push_back(r.getIdReserva());
	}
	return ids;
}

std::vector<unsigned int> GestorHotel::ReservasFinalizadasSinCheckIn(const FechaHora& ahora) const {
	std::vector<unsigned int> ids;
	for (const Reserva& r : m_reservas) {
		if (r.Estado(ahora) != EstadoReserva::Finalizada) continue;
		if (BuscarEstadiaPorReserva(r.getIdReserva()) != nullptr) continue;
		ids.push_back(r.getIdReserva());
	}
	return ids;
}

std::vector<size_t> GestorHotel::ReservasVencidas(const FechaHora& ahora) const {
	std::vector<size_t> indices;
	for (size_t i = 0; i < m_reservas.size(); ++i) {
		const Reserva& r = m_reservas[i];
		// Solo reservas futuras (no check-in a�n) que vencieron
		if (r.Estado(ahora) == EstadoReserva::Futura && r.estaVencida(ahora)) {
			indices.push_back(i);
		}
	}
	return indices;
}

std::vector<size_t> GestorHotel::ReservasEnVentanaLateCheckin(const FechaHora& ahora) const {
	std::vector<size_t> indices;
	for (size_t i = 0; i < m_reservas.size(); ++i) {
		const Reserva& r = m_reservas[i];
		if (r.Estado(ahora) == EstadoReserva::Futura && r.estaEnVentanaLateCheckin(ahora)) {
			indices.push_back(i);
		}
	}
	return indices;
}

std::vector<size_t> GestorHotel::ReservasConEstadiaVencidaSinCheckOut(const Fecha& hoy) const {
	std::vector<size_t> indices;
	for (size_t i = 0; i < m_estadias.size(); ++i) {
		const Estadia& e = m_estadias[i];
		if (e.getEstado() != EstadoEstadia::EnCurso) continue;
		if (!e.getFechaCheckOut().esValida()) continue; // ya tiene check-out
		
		const Reserva* r = BuscarReservaPorId(e.getIdReserva());
		if (r == nullptr) continue;
		
		Fecha fechaSalidaProg = r->getFechaSalida();
		if (hoy >= fechaSalidaProg) {
			// Encontrar el �ndice en m_reservas
			for (size_t j = 0; j < m_reservas.size(); ++j) {
				if (m_reservas[j].getIdReserva() == e.getIdReserva()) {
					indices.push_back(j);
					break;
				}
			}
		}
	}
	return indices;
}

ResultadoOperacion GestorHotel::ExtenderCheckIn(unsigned int idReserva, unsigned int nuevaHoraLimite,
                                                 float precioLate) {
	Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return ResultadoOperacion::NoExiste;

	if (r->getEsLateCheckin()) return ResultadoOperacion::DatosInvalidos;

	// Validar hora l�mite (debe ser mayor a la actual, t�picamente 15 o 16)
	if (nuevaHoraLimite <= r->getHoraLimiteCheckIn() || nuevaHoraLimite > 23) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Calcular precio late check-in: 10% del precio de la noche si no se especifico otro valor
	if (precioLate <= 0.0f) {
		float precioNoche = r->getPrecioNoche();
		if (precioNoche > 0.0f) {
			precioLate = precioNoche * 0.10f; // 10% de recargo por check-in tardio
		}
	}
	// Extender fecha de vencimiento al mismo d�a con la nueva hora l�mite
	FechaHora nuevoVencimiento(r->getFechaInicio().getDia(), r->getFechaInicio().getMes(),
							   r->getFechaInicio().getAnio(), nuevaHoraLimite, 0);
	r->setHoraLimiteCheckIn(nuevaHoraLimite);
	r->setEsLateCheckin(true);
	r->setPrecioLateCheckin(precioLate);
	r->setFechaVencimientoValida(nuevoVencimiento);
	GuardarReservas();

	return ResultadoOperacion::Correcto;
}

bool GestorHotel::EsValidaParaCheckIn(unsigned int idReserva, const FechaHora& fechaHora) const {
	const Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return false;

	// Ya tiene check-in (estadia)
	if (BuscarEstadiaPorReserva(idReserva) != nullptr) return false;

	// Debe estar futura, tardía o en curso (no finalizada)
	EstadoReserva est = r->Estado(fechaHora);
	if (est != EstadoReserva::Futura && est != EstadoReserva::Tardia && est != EstadoReserva::EnCurso) return false;

	// Debe no estar vencida
	if (r->estaVencida(fechaHora)) return false;

	return true;
}

std::vector<size_t> GestorHotel::ReservasListasParaCheckIn(const FechaHora& ahora) const {
	std::vector<size_t> indices;
	for (size_t i = 0; i < m_reservas.size(); ++i) {
		const Reserva& r = m_reservas[i];

		// Solo reservas futuras, tardías o en curso (no finalizadas)
		EstadoReserva est = r.Estado(ahora);
		if (est != EstadoReserva::Futura && est != EstadoReserva::Tardia && est != EstadoReserva::EnCurso) continue;

		// La fecha de inicio debe ser hoy o anterior (ya lleg� el d�a)
		if (r.getFechaInicio() != ahora.getFecha()) continue;

		// Ya no tiene estad�a (no se hizo check-in a�n)
		if (BuscarEstadiaPorReserva(r.getIdReserva()) != nullptr) continue;

		// No debe estar vencida
		if (r.estaVencida(ahora)) continue;

		indices.push_back(i);
	}
	return indices;
}

void GestorHotel::GuardarHabitaciones() {
	m_habitacionRepo.Guardar(m_habitaciones, "habitaciones.dat");
}

void GestorHotel::GuardarHuespedes() {
	m_huespedRepo.Guardar(m_huespedes, "huespedes.dat");
}

void GestorHotel::GuardarReservas() {
	m_reservaRepo.GuardarReservas(m_reservas, "reservas.dat");
	m_reservaRepo.GuardarMeta(m_reservas, "reservas_meta.dat");
}

void GestorHotel::GuardarEstadias() {
	m_estadiaRepo.Guardar(m_estadias, "estadias.dat");
}

void GestorHotel::GuardarPagos() {
	m_pagoRepo.Guardar(m_pagos, "pagos.dat");
}

void GestorHotel::GuardarTodo() {
	GuardarHabitaciones();
	GuardarHuespedes();
	GuardarReservas();
	GuardarEstadias();
	GuardarPagos();
}

void GestorHotel::GuardarEnArchivo() {
	GuardarTodo();
}

void GestorHotel::CargarDesdeArchivo() {
	for (Habitacion* h : m_habitaciones) {
		delete h;
	}
	m_habitaciones.clear();
	m_huespedes.clear();
	m_reservas.clear();
	m_estadias.clear();
	m_pagos.clear();

	m_habitacionRepo.Cargar(m_habitaciones, "habitaciones.dat");
	m_huespedRepo.Cargar(m_huespedes, "huespedes.dat");
	m_reservaRepo.CargarReservas(m_reservas, "reservas.dat");
	RelinkearReservas();

	vector<ReservaMeta> metas;
	m_reservaRepo.CargarMeta(metas, "reservas_meta.dat");

	std::set<unsigned int> idsUsados;
	unsigned int maxId = 0;
	for (size_t i = 0; i < m_reservas.size(); ++i) {
		Reserva& r = m_reservas[i];
		unsigned int id = (i < metas.size()) ? metas[i].getId() : 0;
		if (id == 0 || idsUsados.find(id) != idsUsados.end()) {
			id = maxId + 1;
		}
		idsUsados.insert(id);
		maxId = std::max(maxId, id);
		r.setIdReserva(id);

		if (i < metas.size() && metas[i].getPrecioNoche() > 0.0f) {
			r.setPrecioSnapshot(metas[i].getPrecioNoche(), metas[i].getTarifaPorPersona());
		} else {
			Habitacion* h = BuscarHabitacion(r.getNumeroHabitacion());
			if (h != nullptr) {
				bool porPersona = (h->Tipo() == TipoHabitacion::Compartida);
				r.setPrecioSnapshot(h->CalcularTarifa(1, 1), porPersona);
			}
		}
	}

	m_estadiaRepo.Cargar(m_estadias, "estadias.dat");
	m_pagoRepo.Cargar(m_pagos, "pagos.dat");

	// No reutilizar identificadores que sigan referenciados por estadias o
	// pagos (por ejemplo, pagos de una reserva dada de baja por no-show).
	unsigned int maxReferenciaReserva = maxId;
	for (const Estadia& e : m_estadias) {
		maxReferenciaReserva = std::max(maxReferenciaReserva, e.getIdReserva());
	}
	for (const Pago& p : m_pagos) {
		maxReferenciaReserva = std::max(maxReferenciaReserva, p.getIdReserva());
	}
	m_siguiente_id_reserva = maxReferenciaReserva + 1;

	unsigned int maxPago = 0;
	for (const Pago& p : m_pagos) {
		maxPago = std::max(maxPago, p.getId());
	}
	m_siguiente_id_pago = maxPago + 1;
}

float GestorHotel::CalcularCargosExtraPendientes(unsigned int idReserva, const FechaHora& ahora) const {
	const Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return 0.0f;

	const Estadia* e = BuscarEstadiaPorReserva(idReserva);
	if (e == nullptr) return 0.0f; // Sin check-in, no hay cargos extra aún

	// Si la estadía ya finalizó, el cargo se calcula hasta la salida real,
	// no hasta la fecha actual (puede seguir avanzando el simulador).
	Fecha fechaReferencia = ahora.getFecha();
	if (e->getEstado() == EstadoEstadia::Finalizada && e->getFechaCheckOut().esValida()) {
		fechaReferencia = e->getFechaCheckOut();
	}

	float totalExtra = 0.0f;
	float precioNoche = r->getPrecioNoche();
	if (precioNoche <= 0.0f) return 0.0f;

	// 1. Cargo por check-in temprano (antes de 10:00) - verificar si ya se pagó
	if (e->getFechaCheckIn() == r->getFechaInicio()) {
		// Verificar si el check-in fue antes de las 10:00
		// Como no guardamos la hora del check-in en Estadia, aproximamos:
		// Si la reserva está en estado Tardía o EnCurso y el check-in fue hoy,
		// podríamos verificar pagos con observaciones "Recargo por check-in temprano"
		// Pero para simplificar, calculamos basado en la estadía actual
	}

	// 2. Cargo por noches extra (late check-out) - si la fecha actual > fechaSalida programada
	if (fechaReferencia > r->getFechaSalida()) {
		int nochesExtra = r->getFechaSalida().CalcularNochesHasta(fechaReferencia);
		if (nochesExtra > 0) {
			// Verificar si ya se registró este cargo en pagos
			float yaCobradoExtra = 0.0f;
			for (const Pago& p : m_pagos) {
				if (p.getIdReserva() == idReserva && p.getTipo() == TipoPago::Saldo &&
				    p.getObservaciones().find("Cargo por noches extra") != std::string::npos) {
					yaCobradoExtra += p.getMonto();
				}
			}
			float montoExtra = precioNoche * nochesExtra;
			if (montoExtra > yaCobradoExtra) {
				totalExtra += montoExtra - yaCobradoExtra;
			}
		}
	}

	return totalExtra;
}

GestorHotel::DesglosePago GestorHotel::CalcularDesglosePago(unsigned int idReserva, const FechaHora& ahora) const {
	DesglosePago d;
	const Reserva* r = BuscarReservaPorId(idReserva);
	if (r == nullptr) return d;

	d.totalBase = r->CalcularTotal();
	d.cargosExtra = CalcularCargosExtraPendientes(idReserva, ahora);
	d.totalConExtras = d.totalBase + d.cargosExtra;
	d.pagado = TotalPagadoReserva(idReserva);
	d.pendiente = d.totalConExtras - d.pagado;
	if (d.pendiente < 0.0f) d.pendiente = 0.0f;
	d.montoSugerido = d.pendiente;

	return d;
}

std::vector<unsigned int> GestorHotel::ProcesarBajasVencimiento(const FechaHora& ahora) {
	std::vector<unsigned int> bajas;
	std::vector<unsigned int> paraBaja = ReservasParaBajaPorVencimiento(ahora);
	for (unsigned int id : paraBaja) {
		if (EliminarReservaNoShow(id) == ResultadoOperacion::Correcto) {
			bajas.push_back(id);
		}
	}
	if (!bajas.empty()) {
		GuardarEnArchivo();
	}
	return bajas;
}

ResultadoOperacion GestorHotel::CrearReserva(unsigned int numeroHabitacion, unsigned int dni,
                                             unsigned int cantidadHuespedes,
                                             const Fecha& checkIn, const Fecha& checkOut,
                                             const FechaHora& ahoraEfectiva) {
	// Validar fechas
	if (!checkIn.esValida() || !checkOut.esValida() || checkOut <= checkIn) {
		return ResultadoOperacion::DatosInvalidos;
	}
	if (cantidadHuespedes == 0) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Buscar habitación
	Habitacion* h = BuscarHabitacion(numeroHabitacion);
	if (h == nullptr) {
		return ResultadoOperacion::NoExiste;
	}

	// Validar disponibilidad (excluyendo la propia reserva si ya existiera, pero
	// aquí es una reserva nueva, así que no hay que excluirse a sí misma).
	if (!HabitacionDisponibleEnRango(numeroHabitacion, checkIn, checkOut, cantidadHuespedes)) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Construir la reserva (puntero a habitación se relinkea después si es necesario)
	Reserva r(h, numeroHabitacion, dni, cantidadHuespedes, checkIn, checkOut);
	r.setFechaCreacion(ahoraEfectiva);
	r.setFechaVencimientoValida(ahoraEfectiva.SumarHoras(24));

	return AgregarReserva(r);
}

ResultadoOperacion GestorHotel::RealizarCheckOut(size_t indiceReserva, const Fecha& fecha,
                                                 const std::string& usuario,
                                                 bool forzarSalidaPasada) {
	if (indiceReserva >= m_reservas.size()) {
		return ResultadoOperacion::NoExiste;
	}

	const Reserva& r = m_reservas[indiceReserva];
	unsigned int idReserva = r.getIdReserva();
	Fecha inicio = r.getFechaInicio();
	Fecha salida = r.getFechaSalida();

	// No se puede hacer check-out antes de la fecha de entrada
	if (fecha < inicio) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// No se puede hacer check-out el mismo día de entrada (al menos una noche)
	if (fecha == inicio) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Verificar estadía existente
	const Estadia* estadia = BuscarEstadiaPorReserva(idReserva);
	if (estadia != nullptr && estadia->getEstado() == EstadoEstadia::Finalizada) {
		return ResultadoOperacion::YaExiste;
	}

	// Validar saldo pendiente
	float saldo = SaldoPendienteReserva(idReserva);
	if (saldo > 0.005f) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Si la fecha de check-out es posterior a la salida programada y no se fuerza,
	// se considera que la estadía ya venció (la UI debe preguntar al usuario).
	if (fecha > salida && !forzarSalidaPasada) {
		return ResultadoOperacion::DatosInvalidos;
	}

	// Si la fecha de check-out es anterior a la salida programada, acortar la reserva
	if (fecha < salida) {
		ResultadoOperacion acortar = ModificarReservaSalida(indiceReserva, fecha);
		if (acortar != ResultadoOperacion::Correcto) {
			return acortar;
		}
	}

	return RegistrarCheckOut(idReserva, fecha, usuario);
}

std::vector<GestorHotel::InfoHuespedGrid> GestorHotel::ObtenerInfoHuespedesGrid() const {
	std::vector<InfoHuespedGrid> resultado;

	for (const Huesped& h : m_huespedes) {
		InfoHuespedGrid info;
		info.dni = h.getDni();
		info.nombre = h.getNombre();
		info.apellido = h.getApellido();
		info.correo = h.getCorreoElectronico();

		// Contar reservas donde este DNI es el responsable
		unsigned int cantReservas = 0;
		for (const Reserva& res : m_reservas) {
			if (res.getDniResponsable() == h.getDni()) {
				++cantReservas;
			}
		}
		info.cantReservas = cantReservas;

		// Contar estadias que incluyan a este huesped
		unsigned int cantEstadias = 0;
		for (const Estadia& e : m_estadias) {
			bool encontrado = false;
			for (unsigned int dni : e.getDnisHuespedes()) {
				if (dni == h.getDni()) {
					encontrado = true;
					break;
				}
			}
			// Compatibilidad con estadias anteriores que solo guardaban nombres
			if (!encontrado && !e.getDnisHuespedes().empty()) {
				encontrado = false;
			} else if (!encontrado) {
				std::string completo = std::string(h.getNombre()) + " " + h.getApellido();
				for (const std::string& nombre : e.getNombresHuespedes()) {
					if (nombre == completo) {
						encontrado = true;
						break;
					}
				}
			}
			if (encontrado) {
				++cantEstadias;
			}
		}
		info.cantEstadias = cantEstadias;

		resultado.push_back(info);
	}

	return resultado;
}
