import javax.jms.*;
import org.apache.activemq.ActiveMQConnectionFactory;
import com.sun.net.httpserver.HttpServer;
import com.sun.net.httpserver.HttpHandler;
import com.sun.net.httpserver.HttpExchange;

import java.io.IOException;
import java.io.OutputStream;
import java.net.InetSocketAddress;

public class Producer {
    private static MessageProducer producer;
    private static Session session;

    public static void main(String[] args) throws Exception {
        // Leer host y puerto de variables de entorno (default activemq:61616)
        String host = System.getenv().getOrDefault("ACTIVEMQ_HOST", "activemq");
        String port = System.getenv().getOrDefault("ACTIVEMQ_PORT", "61616");
        String brokerUrl = "tcp://" + host + ":" + port;

        // Conexión a ActiveMQ
        ConnectionFactory factory = new ActiveMQConnectionFactory(brokerUrl);
        Connection connection = factory.createConnection();
        connection.start();
        session = connection.createSession(false, Session.AUTO_ACKNOWLEDGE);
        Destination queue = session.createQueue("test.queue");
        producer = session.createProducer(queue);

        // Iniciar servidor HTTP en puerto 8080
        HttpServer server = HttpServer.create(new InetSocketAddress(8080), 0);
        server.createContext("/", new ProducerHandler());
        server.setExecutor(null);
        server.start();
        System.out.println("🚀 Producer HTTP server listening on port 8080");
    }

    static class ProducerHandler implements HttpHandler {
        @Override
        public void handle(HttpExchange exchange) throws IOException {
            String response;
            try {
                String messageText = "Mensaje desde Producer " + System.currentTimeMillis();
                TextMessage message = session.createTextMessage(messageText);
                producer.send(message);

                response = "✅ Mensaje enviado: " + messageText;
                exchange.sendResponseHeaders(200, response.getBytes().length);
            } catch (Exception e) {
                response = "❌ Error enviando mensaje: " + e.getMessage();
                exchange.sendResponseHeaders(500, response.getBytes().length);
            }

            try (OutputStream os = exchange.getResponseBody()) {
                os.write(response.getBytes());
            }
        }
    }
}
