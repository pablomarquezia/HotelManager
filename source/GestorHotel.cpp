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

void CargarHabitaciones(vector<Habitacion*>& habitaciones, const string& ruta) {
	ifstream in(ruta, ios::binary);
	if (!in) return;

	for (Habitacion* h : habitaciones) {
		delete h;
	}
	habitaciones.clear();

	unsigned int cantidad = 0;
	in.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));
	if (!in) return;

	for (unsigned int i = 0; i < cantidad; ++i) {
		TipoHabitacion tipo;
		unsigned int numero = 0, piso = 0, capacidad = 0;
		float precio = 0.0f;
		bool disponible = true;

		in.read(reinterpret_cast<char*>(&tipo), sizeof(tipo));
		in.read(reinterpret_cast<char*>(&numero), sizeof(numero));
		in.read(reinterpret_cast<char*>(&piso), sizeof(piso));
		in.read(reinterpret_cast<char*>(&capacidad), sizeof(capacidad));
		in.read(reinterpret_cast<char*>(&precio), sizeof(precio));
		in.read(reinterpret_cast<char*>(&disponible), sizeof(disponible));
		if (!in) break;

		Habitacion* h = nullptr;

		if (tipo == TipoHabitacion::Estandar) {
			h = new Habitacion(numero, piso, capacidad, precio, disponible);
		} else if (tipo == TipoHabitacion::Suite) {
			bool premium = false;
			float interes = 0.0f;
			in.read(reinterpret_cast<char*>(&premium), sizeof(premium));
			in.read(reinterpret_cast<char*>(&interes), sizeof(interes));
			if (!in) break;
			h = new HabitacionSuite(numero, piso, capacidad, precio, disponible, premium, interes);
		} else if (tipo == TipoHabitacion::Compartida) {
			h = new HabitacionCompartida(numero, piso, capacidad, precio, disponible);
		}

		if (h != nullptr) {
			habitaciones.push_back(h);
		}
	}
}

void GuardarHabitaciones(const vector<Habitacion*>& habitaciones, const string& ruta) {
	ofstream out(ruta, ios::binary);
	if (!out) return;

	unsigned int cantidad = static_cast<unsigned int>(habitaciones.size());
	out.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad));

	for (const Habitacion* h : habitaciones) {
		TipoHabitacion tipo = h->Tipo();
		out.write(reinterpret_cast<const char*>(&tipo), sizeof(tipo));

		unsigned int numero = h->getNumero();
		unsigned int piso = h->getPiso();
		unsigned int capacidad = h->getCapacidad();
		float precio = h->getPrecio();
		bool disponible = h->getDisponibilidad();

		out.write(reinterpret_cast<const char*>(&numero), sizeof(numero));
		out.write(reinterpret_cast<const char*>(&piso), sizeof(piso));
		out.write(reinterpret_cast<const char*>(&capacidad), sizeof(capacidad));
		out.write(reinterpret_cast<const char*>(&precio), sizeof(precio));
		out.write(reinterpret_cast<const char*>(&disponible), sizeof(disponible));

		if (tipo == TipoHabitacion::Suite) {
			const HabitacionSuite* hs = static_cast<const HabitacionSuite*>(h);
			bool premium = hs->getServicioPremium();
			float interes = hs->getInteresServicio();
			out.write(reinterpret_cast<const char*>(&premium), sizeof(premium));
			out.write(reinterpret_cast<const char*>(&interes), sizeof(interes));
		}
		// Estandar y Compartida no tienen campos extra por ahora
	}
}

void CargarHuespedes(vector<Huesped>& huespedes, const string& ruta) {
	ifstream in(ruta, ios::binary);
	if (!in) return;

	huespedes.clear();

	unsigned int cantidad = 0;
	in.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));
	if (!in) return;

	for (unsigned int i = 0; i < cantidad; ++i) {
		Huesped h;
		in.read(reinterpret_cast<char*>(&h), sizeof(Huesped));
		if (!in) break;
		huespedes.push_back(h);
	}
}

void GuardarHuespedes(const vector<Huesped>& huespedes, const string& ruta) {
	ofstream out(ruta, ios::binary);
	if (!out) return;

	unsigned int cantidad = static_cast<unsigned int>(huespedes.size());
	out.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad));

	for (const Huesped& h : huespedes) {
		out.write(reinterpret_cast<const char*>(&h), sizeof(Huesped));
	}
}

void CargarReservas(vector<Reserva>& reservas, const string& ruta) {
	ifstream in(ruta, ios::binary);
	if (!in) return;

	reservas.clear();

	unsigned int cantidad = 0;
	in.read(reinterpret_cast<char*>(&cantidad), sizeof(cantidad));
	if (!in) return;

	for (unsigned int i = 0; i < cantidad; ++i) {
		unsigned int numero_habitacion = 0;
		unsigned int dni = 0;
		unsigned int cant_huespedes = 0;
		unsigned int grupo = 0;
		Fecha fechaIn;
		Fecha fechaOut;

		in.read(reinterpret_cast<char*>(&numero_habitacion), sizeof(numero_habitacion));
		in.read(reinterpret_cast<char*>(&dni), sizeof(dni));
		in.read(reinterpret_cast<char*>(&cant_huespedes), sizeof(cant_huespedes));
		in.read(reinterpret_cast<char*>(&grupo), sizeof(grupo));
		in.read(reinterpret_cast<char*>(&fechaIn), sizeof(Fecha));
		in.read(reinterpret_cast<char*>(&fechaOut), sizeof(Fecha));
		if (!in) break;

		// m_habitacion se relinkea despues de cargar todas las habitaciones
		reservas.push_back(Reserva(nullptr, numero_habitacion, dni, cant_huespedes, fechaIn, fechaOut, grupo));
	}
}

void GuardarReservas(const vector<Reserva>& reservas, const string& ruta) {
	ofstream out(ruta, ios::binary);
	if (!out) return;

	unsigned int cantidad = static_cast<unsigned int>(reservas.size());
	out.write(reinterpret_cast<const char*>(&cantidad), sizeof(cantidad));

	for (const Reserva& r : reservas) {
		unsigned int numero_habitacion = r.getNumeroHabitacion();
		unsigned int dni = r.getDniResponsable();
		unsigned int cant_huespedes = r.getCantidadHuespedes();
		unsigned int grupo = r.getGrupoReserva();
		Fecha fechaIn = r.getFechaInicio();
		Fecha fechaOut = r.getFechaSalida();

		out.write(reinterpret_cast<const char*>(&numero_habitacion), sizeof(numero_habitacion));
		out.write(reinterpret_cast<const char*>(&dni), sizeof(dni));
		out.write(reinterpret_cast<const char*>(&cant_huespedes), sizeof(cant_huespedes));
		out.write(reinterpret_cast<const char*>(&grupo), sizeof(grupo));
		out.write(reinterpret_cast<const char*>(&fechaIn), sizeof(Fecha));
		out.write(reinterpret_cast<const char*>(&fechaOut), sizeof(Fecha));
	}
}

// ---------------------------------------------------------------------------
// Persistencia lateral (reservas_meta.dat, estadias.dat y pagos.dat)
// ---------------------------------------------------------------------------
// reservas.dat conserva su formato historico. Los datos nuevos se guardan en
// archivos separados para no romper compatibilidad con versiones anteriores.

const unsigned int MAGIC_RESERVAS_META = 0x484D524D; // HMRM
const unsigned int MAGIC_ESTADIAS      = 0x484D4553; // HMES
const unsigned int MAGIC_PAGOS         = 0x484D5047; // HMPG
const unsigned int VERSION_DATOS       = 1;
const unsigned int VERSION_ESTADIAS    = 2; // agrega los DNI de las personas hospedadas

class ReservaMetaArchivo {
private:
	unsigned int m_id;
	float m_precioNoche;
	bool m_tarifaPorPersona;

public:
	ReservaMetaArchivo() : m_id(0), m_precioNoche(0.0f), m_tarifaPorPersona(false) {}

	unsigned int getId() const { return m_id; }
	float getPrecioNoche() const { return m_precioNoche; }
	bool getTarifaPorPersona() const { return m_tarifaPorPersona; }

	void setId(unsigned int id) { m_id = id; }
	void setPrecioNoche(float precio) { m_precioNoche = precio; }
	void setTarifaPorPersona(bool porPersona) { m_tarifaPorPersona = porPersona; }
};

template <typename T>
bool EscribirBinario(ofstream& out, const T& valor) {
	out.write(reinterpret_cast<const char*>(&valor), sizeof(T));
	return out.good();
}

template <typename T>
bool LeerBinario(ifstream& in, T& valor) {
	in.read(reinterpret_cast<char*>(&valor), sizeof(T));
	return in.good();
}

bool EscribirCadena(ofstream& out, const string& texto) {
	unsigned int longitud = static_cast<unsigned int>(texto.size());
	if (!EscribirBinario(out, longitud)) return false;
	if (longitud > 0) out.write(texto.data(), longitud);
	return out.good();
}

bool LeerCadena(ifstream& in, string& texto) {
	unsigned int longitud = 0;
	if (!LeerBinario(in, longitud)) return false;
	if (longitud > 100000) return false;
	texto.assign(longitud, '\0');
	if (longitud > 0) in.read(&texto[0], longitud);
	return in.good();
}

bool AbrirArchivoTemporal(ofstream& out, const string& ruta) {
	out.open((ruta + ".tmp").c_str(), ios::binary | ios::trunc);
	return out.good();
}

bool FinalizarArchivoTemporal(ofstream& out, const string& ruta) {
	out.close();
	if (!out) {
		std::remove((ruta + ".tmp").c_str());
		return false;
	}
	if (std::rename((ruta + ".tmp").c_str(), ruta.c_str()) != 0) {
		std::remove((ruta + ".tmp").c_str());
		return false;
	}
	return true;
}

bool GuardarReservasMeta(const vector<Reserva>& reservas, const string& ruta) {
	ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int magic = MAGIC_RESERVAS_META;
	unsigned int version = VERSION_DATOS;
	unsigned int cantidad = static_cast<unsigned int>(reservas.size());
	if (!EscribirBinario(out, magic) || !EscribirBinario(out, version) ||
	    !EscribirBinario(out, cantidad)) {
		return false;
	}

	for (const Reserva& r : reservas) {
		unsigned int id = r.getIdReserva();
		float precio = r.getPrecioNoche();
		unsigned int porPersona = r.getTarifaPorPersona() ? 1u : 0u;
		if (!EscribirBinario(out, id) || !EscribirBinario(out, precio) ||
		    !EscribirBinario(out, porPersona)) {
			return false;
		}
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool CargarReservasMeta(vector<ReservaMetaArchivo>& metas, const string& ruta) {
	metas.clear();
	ifstream in(ruta.c_str(), ios::binary);
	if (!in) return false;

	unsigned int magic = 0, version = 0, cantidad = 0;
	if (!LeerBinario(in, magic) || !LeerBinario(in, version) ||
	    !LeerBinario(in, cantidad)) {
		return false;
	}
	if (magic != MAGIC_RESERVAS_META || version != VERSION_DATOS) return false;

	for (unsigned int i = 0; i < cantidad; ++i) {
		ReservaMetaArchivo meta;
		unsigned int id = 0;
		float precioNoche = 0.0f;
		unsigned int porPersona = 0;
		if (!LeerBinario(in, id) || !LeerBinario(in, precioNoche) ||
		    !LeerBinario(in, porPersona)) {
			metas.clear();
			return false;
		}
		meta.setId(id);
		meta.setPrecioNoche(precioNoche);
		meta.setTarifaPorPersona(porPersona != 0);
		metas.push_back(meta);
	}

	return true;
}

bool GuardarEstadias(const vector<Estadia>& estadias, const string& ruta) {
	ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int magic = MAGIC_ESTADIAS;
	unsigned int version = VERSION_ESTADIAS;
	unsigned int cantidad = static_cast<unsigned int>(estadias.size());
	if (!EscribirBinario(out, magic) || !EscribirBinario(out, version) ||
	    !EscribirBinario(out, cantidad)) {
		return false;
	}

	for (const Estadia& e : estadias) {
		unsigned int estado = static_cast<unsigned int>(e.getEstado());
		unsigned int cantidadNombres = static_cast<unsigned int>(e.getNombresHuespedes().size());
		if (!EscribirBinario(out, e.getIdReserva()) ||
		    !EscribirBinario(out, e.getNumeroHabitacion()) ||
		    !EscribirBinario(out, e.getFechaCheckIn()) ||
		    !EscribirBinario(out, e.getFechaCheckOut()) ||
		    !EscribirBinario(out, estado) ||
		    !EscribirBinario(out, e.getCantidadHuespedes()) ||
		    !EscribirCadena(out, e.getUsuarioCheckIn()) ||
		    !EscribirCadena(out, e.getUsuarioCheckOut()) ||
		    !EscribirCadena(out, e.getObservaciones()) ||
		    !EscribirBinario(out, cantidadNombres)) {
			return false;
		}

		for (const string& nombre : e.getNombresHuespedes()) {
			if (!EscribirCadena(out, nombre)) return false;
		}

		unsigned int cantidadDnis = static_cast<unsigned int>(e.getDnisHuespedes().size());
		if (!EscribirBinario(out, cantidadDnis)) return false;
		for (unsigned int dni : e.getDnisHuespedes()) {
			if (!EscribirBinario(out, dni)) return false;
		}
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool CargarEstadias(vector<Estadia>& estadias, const string& ruta) {
	estadias.clear();
	ifstream in(ruta.c_str(), ios::binary);
	if (!in) return false;

	unsigned int magic = 0, version = 0, cantidad = 0;
	if (!LeerBinario(in, magic) || !LeerBinario(in, version) ||
	    !LeerBinario(in, cantidad)) {
		return false;
	}
	if (magic != MAGIC_ESTADIAS || (version != 1 && version != VERSION_ESTADIAS)) return false;

	for (unsigned int i = 0; i < cantidad; ++i) {
		Estadia e;
		unsigned int estado = 0;
		unsigned int cantidadNombres = 0;
		unsigned int idReserva = 0, numeroHabitacion = 0, cantidadHuespedes = 0;
		Fecha fechaCheckIn, fechaCheckOut;
		string usuarioCheckIn, usuarioCheckOut, observaciones;

		if (!LeerBinario(in, idReserva) ||
		    !LeerBinario(in, numeroHabitacion) ||
		    !LeerBinario(in, fechaCheckIn) ||
		    !LeerBinario(in, fechaCheckOut) ||
		    !LeerBinario(in, estado) ||
		    !LeerBinario(in, cantidadHuespedes) ||
		    !LeerCadena(in, usuarioCheckIn) ||
		    !LeerCadena(in, usuarioCheckOut) ||
		    !LeerCadena(in, observaciones) ||
		    !LeerBinario(in, cantidadNombres)) {
			break;
		}

		e.setIdReserva(idReserva);
		e.setNumeroHabitacion(numeroHabitacion);
		e.setFechaCheckIn(fechaCheckIn);
		e.setFechaCheckOut(fechaCheckOut);
		e.setCantidadHuespedes(cantidadHuespedes);
		e.setUsuarioCheckIn(usuarioCheckIn);
		e.setUsuarioCheckOut(usuarioCheckOut);
		e.setObservaciones(observaciones);

		if (estado > static_cast<unsigned int>(EstadoEstadia::NoShow)) {
			e.setEstado(EstadoEstadia::EnCurso);
		} else {
			e.setEstado(static_cast<EstadoEstadia>(estado));
		}

		if (cantidadNombres > 1000) break;
		e.limpiarNombres();
		for (unsigned int j = 0; j < cantidadNombres; ++j) {
			string nombre;
			if (!LeerCadena(in, nombre)) break;
			e.agregarNombre(nombre);
		}
		if (!in) break;

		e.limpiarDnis();
		if (version >= 2) {
			unsigned int cantidadDnis = 0;
			if (!LeerBinario(in, cantidadDnis)) break;
			if (cantidadDnis > 1000) break;
			for (unsigned int j = 0; j < cantidadDnis; ++j) {
				unsigned int dni = 0;
				if (!LeerBinario(in, dni)) break;
				e.agregarDni(dni);
			}
			if (!in) break;
		}

		if (e.getCantidadHuespedes() == 0) {
			e.setCantidadHuespedes(static_cast<unsigned int>(e.getNombresHuespedes().size()));
		}
		estadias.push_back(e);
	}

	return true;
}

bool GuardarPagos(const vector<Pago>& pagos, const string& ruta) {
	ofstream out;
	if (!AbrirArchivoTemporal(out, ruta)) return false;

	unsigned int magic = MAGIC_PAGOS;
	unsigned int version = VERSION_DATOS;
	unsigned int cantidad = static_cast<unsigned int>(pagos.size());
	if (!EscribirBinario(out, magic) || !EscribirBinario(out, version) ||
	    !EscribirBinario(out, cantidad)) {
		return false;
	}

	for (const Pago& p : pagos) {
		unsigned int metodo = static_cast<unsigned int>(p.getMetodo());
		unsigned int tipo = static_cast<unsigned int>(p.getTipo());
		if (!EscribirBinario(out, p.getId()) ||
		    !EscribirBinario(out, p.getIdReserva()) ||
		    !EscribirBinario(out, p.getFecha()) ||
		    !EscribirBinario(out, p.getMonto()) ||
		    !EscribirBinario(out, metodo) ||
		    !EscribirBinario(out, tipo) ||
		    !EscribirCadena(out, p.getUsuario()) ||
		    !EscribirCadena(out, p.getObservaciones())) {
			return false;
		}
	}

	return FinalizarArchivoTemporal(out, ruta);
}

bool CargarPagos(vector<Pago>& pagos, const string& ruta) {
	pagos.clear();
	ifstream in(ruta.c_str(), ios::binary);
	if (!in) return false;

	unsigned int magic = 0, version = 0, cantidad = 0;
	if (!LeerBinario(in, magic) || !LeerBinario(in, version) ||
	    !LeerBinario(in, cantidad)) {
		return false;
	}
	if (magic != MAGIC_PAGOS || version != VERSION_DATOS) return false;

	for (unsigned int i = 0; i < cantidad; ++i) {
		Pago p;
		unsigned int id = 0, idReserva = 0, metodo = 0, tipo = 0;
		Fecha fecha;
		float monto = 0.0f;
		std::string usuario, observaciones;
		if (!LeerBinario(in, id) ||
		    !LeerBinario(in, idReserva) ||
		    !LeerBinario(in, fecha) ||
		    !LeerBinario(in, monto) ||
		    !LeerBinario(in, metodo) ||
		    !LeerBinario(in, tipo) ||
		    !LeerCadena(in, usuario) ||
		    !LeerCadena(in, observaciones)) {
			break;
		}
		p.setId(id);
		p.setIdReserva(idReserva);
		p.setFecha(fecha);
		p.setMonto(monto < 0.0f ? -monto : monto);
		p.setMetodo((metodo <= static_cast<unsigned int>(MetodoPago::Otro))
			? static_cast<MetodoPago>(metodo) : MetodoPago::Otro);
		p.setTipo((tipo <= static_cast<unsigned int>(TipoPago::Devolucion))
			? static_cast<TipoPago>(tipo) : TipoPago::Saldo);
		p.setUsuario(usuario);
		p.setObservaciones(observaciones);
		pagos.push_back(p);
	}

	return true;
}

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
		if (ahora.getHora() < 10 || ahora.getHora() >= 15) continue;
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

	// Extender fecha de vencimiento al mismo d�a con la nueva hora l�mite
	FechaHora nuevoVencimiento(r->getFechaInicio().getDia(), r->getFechaInicio().getMes(),
							   r->getFechaInicio().getAnio(), nuevaHoraLimite, 0);
	r->setHoraLimiteCheckIn(nuevaHoraLimite);
	r->setEsLateCheckin(true);
	r->setPrecioLateCheckin(precioLate);
	r->setFechaVencimientoValida(nuevoVencimiento);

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

void GestorHotel::GuardarEnArchivo() {
	GuardarHabitaciones(m_habitaciones, "habitaciones.dat");
	GuardarHuespedes(m_huespedes, "huespedes.dat");
	GuardarReservas(m_reservas, "reservas.dat");
	GuardarReservasMeta(m_reservas, "reservas_meta.dat");
	GuardarEstadias(m_estadias, "estadias.dat");
	GuardarPagos(m_pagos, "pagos.dat");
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

	CargarHabitaciones(m_habitaciones, "habitaciones.dat");
	CargarHuespedes(m_huespedes, "huespedes.dat");
	CargarReservas(m_reservas, "reservas.dat");
	RelinkearReservas();

	vector<ReservaMetaArchivo> metas;
	CargarReservasMeta(metas, "reservas_meta.dat");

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

	CargarEstadias(m_estadias, "estadias.dat");
	CargarPagos(m_pagos, "pagos.dat");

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
