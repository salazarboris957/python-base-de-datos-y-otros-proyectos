from flask import Flask, render_template, request, redirect, url_for, session, flash
from models import Database, UserRepository, ContactRepository, LogRepository
from datetime import datetime
import json

def create_app():
    app = Flask(__name__)
    app.secret_key = 'dev-secret-key'

    db = Database()
    db.connect()
    
    # DEMOSTRACIÓN DE INDEPENDENCIA LÓGICA
    user_repo = UserRepository(db)
    contact_repo = ContactRepository(db)
    log_repo = LogRepository(db)

    @app.route('/')
    def index():
        return redirect(url_for('login'))

    # --- LOGIN ---
    @app.route('/login', methods=['GET', 'POST'])
    def login():
        if request.method == 'POST':
            username = request.form['username']
            password = request.form['password']

            user = user_repo.get_by_credentials(username, password)

            print(f"🔍 DEBUG: Intentando login con usuario: '{username}', contraseña: '{password}'")
            
            user = user_repo.get_by_credentials(username, password)
            
            print(f"🔍 DEBUG: Resultado de la consulta: {user}")

            if user:
                session['user'] = user['username']
                return redirect(url_for('menu'))
            else:
                flash('Usuario o contraseña incorrectos.')

        return render_template('login.html')

    # --- MENÚ PRINCIPAL ---
    @app.route('/menu')
    def menu():
        if 'user' not in session:
            return redirect(url_for('login'))
        return render_template('menu.html')

    # --- CRUD DE CONTACTOS ---
    @app.route('/contacts')
    def contacts_list():
        if 'user' not in session:
            return redirect(url_for('login'))

        contacts = contact_repo.get_all()
        return render_template('contacts_list.html', contacts=contacts)

    @app.route('/contact/add', methods=['GET', 'POST'])
    def add_contact():
        if request.method == 'POST':
            name = request.form['name']
            email = request.form['email']
            phone = request.form['phone']
            
            contact_repo.create(name, email, phone)
            flash('Contacto agregado exitosamente!')
            return redirect(url_for('contacts_list'))
        return render_template('contact_form.html')

    @app.route('/contact/edit/<int:id>', methods=['GET', 'POST'])
    def edit_contact(id):
        contact = contact_repo.get_by_id(id)
        if not contact:
            flash('Contacto no encontrado')
            return redirect(url_for('contacts_list'))
            
        if request.method == 'POST':
            name = request.form['name']
            email = request.form['email']
            phone = request.form['phone']
            
            contact_repo.update(id, name, email, phone)
            flash('Contacto actualizado exitosamente!')
            return redirect(url_for('contacts_list'))
        return render_template('contact_form.html', contact=contact)

    @app.route('/contact/delete/<int:id>')
    def delete_contact(id):
        if 'user' not in session:
            return redirect(url_for('login'))
        
        contact = contact_repo.get_by_id(id)
        if contact:
            log_repo.log_deletion(
                table_name='contacts',
                record_id=id,
                record_data=json.dumps(contact, default=str),
                deleted_by=session['user']
            )
        
        contact_repo.delete(id)
        flash('Contacto eliminado exitosamente!')
        return redirect(url_for('contacts_list'))

    # --- CRUD DE USUARIOS ---
    @app.route('/users')
    def users_list():
        if 'user' not in session:
            return redirect(url_for('login'))
        
        users = user_repo.get_all()
        return render_template('users_list.html', users=users)

    @app.route('/user/add', methods=['GET', 'POST'])
    def add_user():
        if 'user' not in session:
            return redirect(url_for('login'))
            
        if request.method == 'POST':
            username = request.form['username']
            password = request.form['password']
            confirm_password = request.form['confirm_password']
            
            if password != confirm_password:
                flash('Las contraseñas no coinciden')
                return render_template('user_form.html')
            
            if user_repo.username_exists(username):
                flash('El nombre de usuario ya existe')
                return render_template('user_form.html')
            
            user_repo.create(username, password)
            flash('Usuario creado exitosamente!')
            return redirect(url_for('users_list'))
            
        return render_template('user_form.html')

    @app.route('/user/edit/<int:id>', methods=['GET', 'POST'])
    def edit_user(id):
        if 'user' not in session:
            return redirect(url_for('login'))
            
        user = user_repo.get_by_id(id)
        if not user:
            flash('Usuario no encontrado')
            return redirect(url_for('users_list'))
            
        if request.method == 'POST':
            username = request.form['username']
            password = request.form['password']
            confirm_password = request.form['confirm_password']
            
            if password and password != confirm_password:
                flash('Las contraseñas no coinciden')
                return render_template('user_form.html', user=user)
            
            if user_repo.username_exists(username, exclude_id=id):
                flash('El nombre de usuario ya existe')
                return render_template('user_form.html', user=user)
            
            if password:
                user_repo.update(id, username, password)
            else:
                user_repo.update(id, username)
                
            flash('Usuario actualizado exitosamente!')
            return redirect(url_for('users_list'))
            
        return render_template('user_form.html', user=user)

    @app.route('/user/delete/<int:id>')
    def delete_user(id):
        if 'user' not in session:
            return redirect(url_for('login'))
            
        current_user = user_repo.get_by_credentials(session['user'], '')
        if current_user and current_user['id'] == id:
            flash('No puedes eliminar tu propio usuario')
            return redirect(url_for('users_list'))
        
        user = user_repo.get_by_id(id)
        if user:
            user_safe = {k: v for k, v in user.items() if k != 'password_hash'}
            log_repo.log_deletion(
                table_name='users',
                record_id=id,
                record_data=json.dumps(user_safe, default=str),
                deleted_by=session['user']
            )
            
        user_repo.delete(id)
        flash('Usuario eliminado exitosamente!')
        return redirect(url_for('users_list'))

    # --- LOG DE ELIMINACIONES ---
    @app.route('/deletion_log')
    def view_deletion_log():
        if 'user' not in session:
            return redirect(url_for('login'))
        
        log_entries = log_repo.get_deletion_log()
        stats = log_repo.get_deletion_stats()
        
        return render_template('deletion_log.html', 
                             log_entries=log_entries,
                             stats=stats)

    # --- REPORTE / DESPLIEGUE ---
    @app.route('/report')
    def report():
        if 'user' not in session:
            return redirect(url_for('login'))
        
        total_contacts, contacts_with_email, contacts_with_phone = contact_repo.get_stats()
        contacts = contact_repo.get_all()
        
        email_percentage = 0
        if total_contacts > 0:
            email_percentage = round((contacts_with_email / total_contacts) * 100, 1)
        
        return render_template('report.html', 
                             contacts=contacts,
                             total_contacts=total_contacts,
                             contacts_with_email=contacts_with_email,
                             contacts_with_phone=contacts_with_phone,
                             email_percentage=email_percentage)

    # --- IMPRIMIR REPORTE ---
    @app.route('/report/print')
    def print_report():
        if 'user' not in session:
            return redirect(url_for('login'))
        
        total_contacts, contacts_with_email, contacts_with_phone = contact_repo.get_stats()
        contacts = contact_repo.get_all()
        
        email_percentage = 0
        if total_contacts > 0:
            email_percentage = round((contacts_with_email / total_contacts) * 100, 1)
        
        return render_template('report_print.html', 
                             contacts=contacts,
                             total_contacts=total_contacts,
                             contacts_with_email=contacts_with_email,
                             contacts_with_phone=contacts_with_phone,
                             email_percentage=email_percentage,
                             now=datetime.now())

    # --- LOGOUT ---
    @app.route('/logout')
    def logout():
        session.clear()
        flash('Sesión cerrada exitosamente')
        return redirect(url_for('login'))

    return app