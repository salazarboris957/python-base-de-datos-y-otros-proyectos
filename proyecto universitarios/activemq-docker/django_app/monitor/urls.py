from django.urls import path
from . import views

urlpatterns = [
    path('', views.dashboard, name='dashboard'),
    path('api/status/', views.get_system_status, name='system_status'),
    path('api/send-message/', views.send_test_message, name='send_message'),
]
