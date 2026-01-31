import sys
import mysql.connector as mysql
from db_connect import get_conn, DB_NAME

def connect():
    return get_conn(DB_NAME)

def listar_series(limit=10):
    with connect() as conn:
        with conn.cursor(dictionary=True) as cur:
            cur.execute("""
                SELECT serie_id, titulo, `año_lanzamiento`, genero
                FROM Series
                ORDER BY serie_id
                LIMIT %s
            """, (limit,))
            rows = cur.fetchall()
            if not rows:
                print("No hay series.")
            for r in rows:
                print(r)


def crear_serie():
    print("\n== Crear Serie ==")

    titulo = input("Titulo: ").strip()
    desc = input("Descripcion: ").strip()

    try:
        anio = int(input("Año de lanzamiento (ej. 2016): ").strip())
    except ValueError:
        print("Año invalido.")
        return

    genero = input("Genero: ").strip()

    with connect() as conn:
        with conn.cursor() as cur:
            cur.execute("""
                INSERT INTO series (titulo, descripcion, año_lanzamiento, genero)
                VALUES (%s, %s, %s, %s)
            """, (titulo, desc, anio, genero))

            conn.commit()
            print("Serie creada con serie_id:", cur.lastrowid)


def buscar_por_titulo():
    print("\n== Buscar Serie por titulo ==")

    patron = input("Texto a buscar: ").strip()

    with connect() as conn:
        with conn.cursor(dictionary=True) as cur:
            cur.execute("""
                SELECT
                    serie_id,
                    titulo,
                    genero
                FROM series
                WHERE titulo LIKE %s
                ORDER BY titulo
            """, (f"%{patron}%",))

            rows = cur.fetchall()

            if not rows:
                print("Sin resultados.")
                return

            for r in rows:
                print(r)


def menu():
    while True:
        print("\n=== Menu NetflixDB ===")
        print("1) Listar series (top 10)")
        print("2) Crear serie")
        print("3) Actualizar serie")
        print("4) Borrar serie")
        print("5) Buscar por titulo")
        print("0) Salir")

        op = input("Elige opcion: ").strip()

        if op == "1":
            listar_series(10)
        elif op == "2":
            crear_serie()
        elif op == "3":
            actualizar_serie()
        elif op == "4":
            borrar_serie()
        elif op == "5":
            buscar_por_titulo()
        elif op == "0":
            print("Adios 👋")
            break
        else:
            print("Opcion invalida")


# Academia Fibonacci Dia 22: Python + MySQL
if __name__ == "__main__":
    try:
        menu()
    except mysql.Error as e:
        print("Error MySQL:", e)
        sys.exit(1)

