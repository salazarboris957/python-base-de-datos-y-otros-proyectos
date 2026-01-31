from getpass import getpass
import models

if __name__ == '__main__':
    username = input('Usuario admin: ').strip()
    password = getpass('Contraseña: ')
    if username and password:
        models.create_user(username, password)
        print('Usuario creado con éxito.')
    else:
        print('Usuario y contraseña son obligatorios.')