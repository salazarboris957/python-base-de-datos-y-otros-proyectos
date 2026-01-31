from django.contrib import admin
from django.urls import path, include
from django.http import JsonResponse

def health_check(request):
    return JsonResponse({"status": "healthy", "service": "django"})

def home(request):
    return JsonResponse({"message": "Bienvenido a Django con ActiveMQ! Ve a /monitor/ para el dashboard"})

urlpatterns = [
    path('admin/', admin.site.urls),
    path('health/', health_check),
    path('monitor/', include('monitor.urls')),  # ← ESTA LÍNEA NUEVA
    path('', home),
]
