
#include "Engine.h"
#include <cstdlib>
#include <ctime>
#include <iostream>
#include <optional>

using namespace std;
using namespace sf;

Engine::Engine()
{
    m_Window.create(
        VideoMode::getDesktopMode(),
        "Particle Animation"
    );

    m_Window.setFramerateLimit(60);

    srand(static_cast<unsigned int>(time(nullptr)));
}

void Engine::run()
{
    Clock clock;

    cout << "Starting Particle unit tests..." << endl;

    Particle p(
        m_Window,
        4,
        {
            static_cast<int>(m_Window.getSize().x / 2),
            static_cast<int>(m_Window.getSize().y / 2)
        }
    );

    p.unitTests();

    cout << "Unit tests complete.  Starting engine..." << endl;

    while (m_Window.isOpen())
    {
        Time elapsed = clock.restart();
        float dtAsSeconds = elapsed.asSeconds();

        input();
        update(dtAsSeconds);
        draw();
    }
}

void Engine::input()
{
    while (const std::optional event = m_Window.pollEvent())
    {
        if (event->is<Event::Closed>())
        {
            m_Window.close();
        }

        if (const auto* key = event->getIf<Event::KeyPressed>())
        {
            if (key->code == Keyboard::Key::Escape)
            {
                m_Window.close();
            }
        }

        if (const auto* mouse =
            event->getIf<Event::MouseButtonPressed>())
        {
            if (mouse->button == Mouse::Button::Left)
            {
                Vector2i mousePosition(
                    mouse->position.x,
                    mouse->position.y
                );

                for (int i = 0; i < 5; i++)
                {
                    int numPoints = 25 + rand() % 26;

                    m_particles.push_back(
                        Particle(m_Window, numPoints, mousePosition)
                    );
                }
            }
        }
    }
}

void Engine::update(float dtAsSeconds)
{
    auto it = m_particles.begin();

    while (it != m_particles.end())
    {
        if (it->getTTL() > 0.0f)
        {
            it->update(dtAsSeconds);
            ++it;
        }
        else
        {
            it = m_particles.erase(it);
        }
    }
}

void Engine::draw()
{
    m_Window.clear(Color::Black);

    for (auto& particle : m_particles)
    {
        m_Window.draw(particle);
    }

    m_Window.display();
}
