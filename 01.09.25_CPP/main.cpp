#include <SFML/Graphics.hpp>
#include <cmath>

using namespace sf;

int main() {
    RenderWindow window(VideoMode({ 200, 200 }), "SFML");
    window.setFramerateLimit(120);

    CircleShape circle(50.f);             // Круг 50px радиус
    circle.setPosition({ 0.f, 0.f });     // Позиция
    circle.setFillColor(Color::Black);

    // Скорость в пикселях/секунду
    Vector2f velocity(180.f, 180.f); 

    Clock clock;

    while (window.isOpen()) {
        while (const std::optional event = window.pollEvent()) {
            if (event->is<Event::Closed>()) window.close();
        }

        float dt = clock.restart().asSeconds();

        // Текущее состояние
        Vector2f pos = circle.getPosition();
        float r = circle.getRadius();
        float W = static_cast<float>(window.getSize().x);
        float H = static_cast<float>(window.getSize().y);

        // Двигаем по времени
        pos += velocity * dt;

        
        // Левая/правая
        if (pos.x <= 0.f) { // Отскок + фиксация на границе, чтобы не проваливаться за стенку
            pos.x = 0.f;
            velocity.x = std::abs(velocity.x);
        }
        else if (pos.x >= W - 2.f * r) {
            pos.x = W - 2.f * r;
            velocity.x = -std::abs(velocity.x);
        }

        // Верх/низ
        if (pos.y <= 0.f) {
            pos.y = 0.f;
            velocity.y = std::abs(velocity.y);
        }
        else if (pos.y >= H - 2.f * r) {
            pos.y = H - 2.f * r;
            velocity.y = -std::abs(velocity.y);
        }

        circle.setPosition(pos);

        window.clear(Color(100, 100, 50));
        window.draw(circle);
        window.display();
    }

    return 0;
}
