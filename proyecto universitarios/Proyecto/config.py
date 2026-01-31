import os

class Config:
    DEBUG = True
    SECRET_KEY = os.environ.get('SECRET_KEY', 'dev-secret-key-change-me')
    
    # CONFIGURACIÓN MYSQL (la que ya tienes)
    MYSQL = {
        'host': 'localhost',
        'port': 3306,
        'user': 'root',
        'password': '1234',
        'database': 'Proyecto_BD',
    }
    
    # CONFIGURACIÓN POSTGRESQL (NUEVA)
    POSTGRESQL = {
        'host': 'localhost',
        'port': 5432,
        'user': 'postgres',           # usuario de PostgreSQL
        'password': 'tu_contraseña',  # contraseña de TU PostgreSQL
        'database': 'Proyecto_BD',
    }
    
    # ELIGE QUÉ BASE DE DATOS USAR
    USE_DATABASE = 'MYSQL'  # Cambiar a 'POSTGRESQL' cuando quieras cambiar
    
    @staticmethod
    def get_connection():
        if Config.USE_DATABASE == 'POSTGRESQL':
            return Config.get_postgres_connection()
        else:
            return Config.get_mysql_connection()
    
    @staticmethod
    def get_postgres_connection():
        try:
            import psycopg2
            from psycopg2 import Error
            connection = psycopg2.connect(
                host=Config.POSTGRESQL['host'],
                database=Config.POSTGRESQL['database'],
                user=Config.POSTGRESQL['user'],
                password=Config.POSTGRESQL['password'],
                port=Config.POSTGRESQL['port']
            )
            print("Conectado a PostgreSQL")
            return connection
        except Error as e:
            print(f"Error conectando a PostgreSQL: {e}")
            return None
    
    @staticmethod
    def get_mysql_connection():
        try:
            import mysql.connector
            from mysql.connector import Error
            connection = mysql.connector.connect(
                host=Config.MYSQL['host'],
                database=Config.MYSQL['database'],
                user=Config.MYSQL['user'],
                password=Config.MYSQL['password'],
                port=Config.MYSQL['port']
            )
            print("Conectado a MySQL")
            return connection
        except Error as e:
            print(f"Error conectando a MySQL: {e}")
            return None