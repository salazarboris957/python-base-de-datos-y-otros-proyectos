import mysql.connector
from mysql.connector import Error
from config import Config


# models.py - VERSIÓN COMPATIBLE CON AMBAS BASES

from config import Config

class Database:
    def __init__(self):
        self.connection = None

    def connect(self):
        try:
            self.connection = Config.get_connection()  # ← ESTA LÍNEA CAMBIA
        except Exception as e:
            print(f"Error al conectar a la base de datos: {e}")

    def execute(self, query, params=None):
        cursor = self.connection.cursor()
        
        # PostgreSQL usa $1, $2... pero mantengamos %s para compatibilidad
        # Adaptar parámetros si es necesario
        cursor.execute(query, params or ())
        self.connection.commit()
        
        # Crear un objeto similar al cursor de MySQL
        class MockCursor:
            def __init__(self, cursor):
                self.cursor = cursor
                self.rowcount = cursor.rowcount
                
            def close(self):
                self.cursor.close()
        
        return MockCursor(cursor)

    def fetch_all(self, query, params=None):
        cursor = self.connection.cursor()
        cursor.execute(query, params or ())
        
        # Convertir resultados a formato dictionary
        columns = [col[0] for col in cursor.description] if cursor.description else []
        results = []
        for row in cursor.fetchall():
            results.append(dict(zip(columns, row)))
        cursor.close()
        return results

    def fetch_one(self, query, params=None):
        cursor = self.connection.cursor()
        cursor.execute(query, params or ())
        
        columns = [col[0] for col in cursor.description] if cursor.description else []
        row = cursor.fetchone()
        cursor.close()
        
        if row and columns:
            return dict(zip(columns, row))
        return None

    def close(self):
        if self.connection:
            self.connection.close()


# DEMOSTRACIÓN DE INDEPENDENCIA LÓGICA - REPOSITORIOS
# Agregar estos métodos a la clase UserRepository en models.py
class UserRepository:
    def __init__(self, db):
        self.db = db
    
    def get_by_credentials(self, username, password):
        return self.db.fetch_one(
            "SELECT * FROM users WHERE username = %s AND password_hash = %s",
            (username, password)
        )
    
    def get_all(self):
        return self.db.fetch_all("SELECT * FROM users ORDER BY username")
    
    def get_by_id(self, user_id):
        return self.db.fetch_one("SELECT * FROM users WHERE id = %s", (user_id,))
    
    def create(self, username, password):
        self.db.execute(
            "INSERT INTO users (username, password_hash) VALUES (%s, %s)",
            (username, password)
        )
    
    def update(self, user_id, username, password=None):
        if password:
            self.db.execute(
                "UPDATE users SET username=%s, password_hash=%s WHERE id=%s",
                (username, password, user_id)
            )
        else:
            self.db.execute(
                "UPDATE users SET username=%s WHERE id=%s",
                (username, user_id)
            )
    
    def delete(self, user_id):
        self.db.execute("DELETE FROM users WHERE id=%s", (user_id,))
    
    def username_exists(self, username, exclude_id=None):
        if exclude_id:
            result = self.db.fetch_one(
                "SELECT id FROM users WHERE username = %s AND id != %s",
                (username, exclude_id)
            )
        else:
            result = self.db.fetch_one(
                "SELECT id FROM users WHERE username = %s",
                (username,)
            )
        return result is not None

class ContactRepository:
    def __init__(self, db):
        self.db = db
    
    def get_all(self):
        return self.db.fetch_all("SELECT * FROM contacts ORDER BY name")
    
    def get_by_id(self, contact_id):
        return self.db.fetch_one("SELECT * FROM contacts WHERE id = %s", (contact_id,))
    
    def create(self, name, email, phone):
        self.db.execute(
            "INSERT INTO contacts (name, email, phone) VALUES (%s, %s, %s)",
            (name, email, phone)
        )
    
    def update(self, contact_id, name, email, phone):
        self.db.execute(
            "UPDATE contacts SET name=%s, email=%s, phone=%s WHERE id=%s",
            (name, email, phone, contact_id)
        )
    
    def delete(self, contact_id):
        self.db.execute("DELETE FROM contacts WHERE id=%s", (contact_id,))
    
    def get_stats(self):
        total = self.db.fetch_one("SELECT COUNT(*) as total FROM contacts")['total']
        with_email = self.db.fetch_one("SELECT COUNT(*) as total FROM contacts WHERE email IS NOT NULL AND email != ''")['total']
        with_phone = self.db.fetch_one("SELECT COUNT(*) as total FROM contacts WHERE phone IS NOT NULL AND phone != ''")['total']
        return total, with_email, with_phone


# Función para crear usuario admin (mantener la existente)
def create_user(username, password):
    db = Database()
    db.connect()
    try:
        db.execute(
            "INSERT INTO users (username, password_hash) VALUES (%s, %s)",
            (username, password)
        )
        print(f"Usuario {username} creado exitosamente")
        return True
    except Exception as e:
        print(f"Error creating user: {e}")
        return False
    finally:
        db.close()
# Agregar al final de models.py
class LogRepository:
    def __init__(self, db):
        self.db = db
    
    def log_deletion(self, table_name, record_id, record_data, deleted_by):
        self.db.execute(
            "INSERT INTO deletion_log (table_name, record_id, record_data, deleted_by) VALUES (%s, %s, %s, %s)",
            (table_name, record_id, record_data, deleted_by)
        )
    
    def get_deletion_log(self):
        return self.db.fetch_all("""
            SELECT * FROM deletion_log 
            ORDER BY deleted_at DESC
        """)
    
    def get_deletion_stats(self):
        return self.db.fetch_all("""
            SELECT table_name, COUNT(*) as count 
            FROM deletion_log 
            GROUP BY table_name 
            ORDER BY count DESC
        """)