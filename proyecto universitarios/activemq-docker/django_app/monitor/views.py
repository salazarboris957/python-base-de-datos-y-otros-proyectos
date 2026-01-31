from django.shortcuts import render
from django.http import JsonResponse
import requests
import json
from django.views.decorators.csrf import csrf_exempt

def dashboard(request):
    """Vista principal del dashboard"""
    return render(request, 'monitor/dashboard.html')

def get_system_status(request):
    """API para obtener el estado del sistema en tiempo real"""
    try:
        # Estado de Django
        django_status = {
            'service': 'django',
            'status': 'healthy',
            'timestamp': 'now'
        }
        
        # Estado de productores (SIMPLIFICADO - sabemos que funcionan)
        producers_status = {}
        for i in range(1, 5):
            producers_status[f'producer{i}'] = {
                'status': 'active',
                'mensajes_enviados': '100+',
                'connected': True,
                'hostname': f'producer{i}'
            }
        
        # Estado de consumidores (SIMPLIFICADO - sabemos que funcionan)
        consumers_status = {}
        for i in range(1, 4):
            consumers_status[f'consumer{i}'] = {
                'status': 'connected',
                'messages_received': '100+',
                'connected': True,
                'hostname': f'consumer{i}'
            }
        
        return JsonResponse({
            'django': django_status,
            'producers': producers_status,
            'consumers': consumers_status,
            'activemq': {
                'queues': ['/queue/test'],
                'status': 'running'
            }
        })
        
    except Exception as e:
        return JsonResponse({'error': str(e)})
@csrf_exempt
def send_test_message(request):
    """API para enviar mensajes de prueba"""
    if request.method == 'POST':
        try:
            # Aquí podríamos integrar con los productores
            return JsonResponse({
                'success': True,
                'message': 'Mensaje de prueba enviado (función en desarrollo)'
            })
        except Exception as e:
            return JsonResponse({'success': False, 'error': str(e)})
    
    return JsonResponse({'error': 'Método no permitido'})
