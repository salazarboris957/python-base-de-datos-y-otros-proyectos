import javax.jms.*;
import org.apache.activemq.ActiveMQConnectionFactory;

public class Consumer {
    public static void main(String[] args) {
        try {
            // Leer host y puerto de variables de entorno
            String host = System.getenv().getOrDefault("ACTIVEMQ_HOST", "activemq");
            String port = System.getenv().getOrDefault("ACTIVEMQ_PORT", "61616");
            String brokerUrl = "tcp://" + host + ":" + port;
            String queueName = "test.queue";

            // Crear conexión con ActiveMQ
            ActiveMQConnectionFactory connectionFactory = new ActiveMQConnectionFactory(brokerUrl);
            Connection connection = connectionFactory.createConnection();
            connection.start();

            // Crear sesión
            Session session = connection.createSession(false, Session.AUTO_ACKNOWLEDGE);

            // Crear cola y consumidor
            Destination destination = session.createQueue(queueName);
            MessageConsumer consumer = session.createConsumer(destination);

            System.out.println("Esperando mensajes de la cola: " + queueName);

            while (true) {
                Message message = consumer.receive();
                if (message instanceof TextMessage) {
                    System.out.println("Mensaje recibido: " + ((TextMessage) message).getText());
                } else {
                    System.out.println("Mensaje recibido: " + message);
                }
            }
        } catch (Exception e) {
            e.printStackTrace();
        }
    }
}
