import struct, random, os
os.makedirs('datos', exist_ok=True)

# HABITACION: 1 byte tipo + 3*unsigned int + 1 byte float + 1 byte bool
def h(tipo, numero, piso, capacidad, precio, disp):
    return struct.pack('BIII', tipo, numero, piso, capacidad) + struct.pack('f', precio) + struct.pack('?', disp)

habitaciones = []
for i in range(1, 11):
    t = random.randint(0, 2)
    hab = h(t, i, random.randint(1, 5), random.randint(1, 4), round(random.uniform(500, 3000), 2), random.choice([True, False]))
    habitaciones.append(hab)
    with open('datos/habitaciones.dat', 'ab') as f:
        f.write(hab)
print('habitaciones.dat OK:', len(habitaciones))

# HUESPED: 4 bytes DNI + 40+40+40 bytes nombre/apellido/correo
def huesped(dni, nom, ape, email):
    d = struct.pack('I', dni)
    n = nome.encode()[:40].ljust(40, b'\x00') if hasattr(nome, 'encode') else nome[:40].ljust(40, b'\x00')
    a = ape.encode()[:40].ljust(40, b'\x00')
    c = email.encode()[:40].ljust(40, b'\x00')
    return d + n + a + c

huespedes = []
for i in range(1, 21):
    d = 10000000 + i
    n = f'Cli{i}'
    a = f'Apellido{i}'
    c = f'cliente{i}@hotel.com'
    h = huesped(d, n, a, c)
    huespedes.append(h)
    with open('datos/huespedes.dat', 'ab') as f:
        f.write(h)
print('huespedes.dat OK:', len(huespedes))

# Reservas simpler - solo guardar lo básico
import struct as st
for i in range(1, 6):
    num_hab = random.randint(1, 10)
    dni = random.randint(10000000, 99999999)
    cant = random.randint(1, 3)
    f_in = '2026-12-0' + str(random.randint(1, 28))
    f_out = '2026-12-0' + str(random.randint(3, 10))
    with open('datos/reservas.dat', 'ab') as f:
        # Formato simple: num_hab(4 bytes) + dni(4 bytes) + cant(4 bytes) + fecha_in(4 bytesYYMMDD) + fecha_out(4 bytes)
        datos = st.pack('IIII', num_hab, int(dni), cant, int(f_out.replace('-', '')))
        f.write(datos)
print('reservas.dat OK: 5 reservas')

# Estadias simple
with open('datos/estadias.dat', 'wb') as f:
    f.write(st.pack('II', 1, 1))  # idReserva=1, num_hab=1
    f.write(st.pack('i', 1))  # fecha_checkin (día ordinal)
    f.write(st.pack('i', 0))  # fecha_checkout (0 = pendiente)
    f.write(st.pack('B', 1))  # estado EnCurso
    f.write(st.pack('B', 2))  # cant_huespedes
    f.write(b'cli1'[:40])  # usuario_checkin
    f.write(b'personal'[:40])  # usuario_checkout
    f.write(b'reserva normal'[:40])  # observaciones
print('estadias.dat OK')

# Pagos simple
with open('datos/pagos.dat', 'wb') as f:
    f.write(st.pack('III', 1, 1, 1000))  # id, idReserva, monto
    f.write(st.pack('BB', 1, 0))  # metodo, tipo
    f.write(b'usuario1'[:40])
    f.write(b'reserva normal'[:40])
print('pagos.dat OK')

print('\\nDatos de prueba generados exitosamente!')
