// static/script.js
function confirmDelete(action, item = 'este elemento') {
    if (confirm(`¿Estás seguro de que quieres eliminar ${item}? Esta acción no se puede deshacer.`)) {
        window.location.href = action;
    }
    return false;
}

function confirmLogout() {
    if (confirm('¿Estás seguro de que quieres cerrar sesión?')) {
        window.location.href = '/logout';
    }
    return false;
}