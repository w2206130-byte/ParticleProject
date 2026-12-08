
#include "Particle.h"
#include <cstdlib>
#include <ctime>
#include <cmath>

Particle::Particle(RenderTarget& target, int numPoints,
    Vector2i mouseClickPosition)
    : m_A(2, numPoints)
{
    // Initialize particle properties
    m_ttl = TTL;
    m_numPoints = numPoints;

    // Random angular velocity between 0 and PI
    m_radiansPerSec =
        ((float)rand() / RAND_MAX) * M_PI;

    // Set up Cartesian coordinate system
    m_cartesianPlane.setCenter(Vector2f(0.0f, 0.0f));

   m_cartesianPlane.setSize(
    Vector2f(
        static_cast<float>(target.getSize().x),
        -static_cast<float>(target.getSize().y)
    )
);

    // Map mouse click to Cartesian coordinates
    m_centerCoordinate =
        target.mapPixelToCoords(
            mouseClickPosition,
            m_cartesianPlane
        );

    // Random horizontal and vertical velocities
    m_vx = 100 + rand() % 401;
    m_vy = 100 + rand() % 401;

    // Randomize horizontal direction
    if (rand() % 2 != 0)
        m_vx *= -1;

    // Randomize colors
    m_color1 = Color::White;

    m_color2 = Color(
        rand() % 256,
        rand() % 256,
        rand() % 256
    );

    // Generate randomized polygon vertices
    float theta =
        ((float)rand() / RAND_MAX) * (M_PI / 2.0);

    float dTheta =
        (2.0 * M_PI) / (numPoints - 1);

    for (int j = 0; j < numPoints; j++)
    {
        float r = 20 + rand() % 61;

        float dx = r * cos(theta);
        float dy = r * sin(theta);

        m_A(0, j) = m_centerCoordinate.x + dx;
        m_A(1, j) = m_centerCoordinate.y + dy;

        theta += dTheta;
    }
}

// Translate the particle by the specified x and y distances
void Particle::translate(double xShift, double yShift)
{
    TranslationMatrix T(xShift, yShift, m_numPoints);

    m_A = T + m_A;

    // Update the particle's center
    m_centerCoordinate.x += xShift;
    m_centerCoordinate.y += yShift;
}

// Rotate the particle around its center
void Particle::rotate(double theta)
{
    // Store the original center
    Vector2f temp = m_centerCoordinate;

    // Move particle to the origin
    translate(-m_centerCoordinate.x, -m_centerCoordinate.y);

    // Create rotation matrix
    RotationMatrix R(theta);

    // Rotate all vertices
    m_A = R * m_A;

    // Move particle back to its original center
    translate(temp.x, temp.y);
}

// Scale the particle around its center
void Particle::scale(double c)
{
    // Store the original center
    Vector2f temp = m_centerCoordinate;

    // Move particle to the origin
    translate(-m_centerCoordinate.x, -m_centerCoordinate.y);

    // Create scaling matrix
    ScalingMatrix S(c);

    // Scale all vertices
    m_A = S * m_A;

    // Move particle back to its original center
    translate(temp.x, temp.y);
}


void Particle::draw(RenderTarget& target, RenderStates states) const
{
    VertexArray lines(
        PrimitiveType::TriangleFan,
        m_numPoints + 1
    );

    // Convert center to pixel coordinates
    Vector2i pixelCenter = target.mapCoordsToPixel(
        m_centerCoordinate,
        m_cartesianPlane
    );

    lines[0].position = Vector2f(
        static_cast<float>(pixelCenter.x),
        static_cast<float>(pixelCenter.y)
    );

    lines[0].color = m_color1;

    // Convert each particle vertex to pixel coordinates
    for (int j = 1; j <= m_numPoints; j++)
    {
        Vector2i pixelPosition = target.mapCoordsToPixel(
            Vector2f(
                static_cast<float>(m_A(0, j - 1)),
                static_cast<float>(m_A(1, j - 1))
            ),
            m_cartesianPlane
        );

        lines[j].position = Vector2f(
            static_cast<float>(pixelPosition.x),
            static_cast<float>(pixelPosition.y)
        );

        lines[j].color = m_color2;
    }

    target.draw(lines, states);
}


void Particle::update(float dt)
{
    // Decrease time to live
    m_ttl -= dt;

    // Rotate the particle
    rotate(dt * m_radiansPerSec);

    // Shrink the particle
    scale(SCALE);

    // Calculate horizontal movement
    float dx = m_vx * dt;

    // Apply gravity to vertical velocity
    m_vy -= G * dt;

    // Calculate vertical movement
    float dy = m_vy * dt;

    // Move the particle
    translate(dx, dy);
}
bool Particle::almostEqual(double a, double b, double eps)
{
	return fabs(a - b) < eps;
}

void Particle::unitTests()
{
    int score = 0;

    cout << "Testing RotationMatrix constructor...";
    double theta = M_PI / 4.0;
    RotationMatrix r(M_PI / 4);
    if (r.getRows() == 2 && r.getCols() == 2 && almostEqual(r(0, 0), cos(theta))
        && almostEqual(r(0, 1), -sin(theta))
        && almostEqual(r(1, 0), sin(theta))
        && almostEqual(r(1, 1), cos(theta)))
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Testing ScalingMatrix constructor...";
    ScalingMatrix s(1.5);
    if (s.getRows() == 2 && s.getCols() == 2
        && almostEqual(s(0, 0), 1.5)
        && almostEqual(s(0, 1), 0)
        && almostEqual(s(1, 0), 0)
        && almostEqual(s(1, 1), 1.5))
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Testing TranslationMatrix constructor...";
    TranslationMatrix t(5, -5, 3);
    if (t.getRows() == 2 && t.getCols() == 3
        && almostEqual(t(0, 0), 5)
        && almostEqual(t(1, 0), -5)
        && almostEqual(t(0, 1), 5)
        && almostEqual(t(1, 1), -5)
        && almostEqual(t(0, 2), 5)
        && almostEqual(t(1, 2), -5))
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    
    cout << "Testing Particles..." << endl;
    cout << "Testing Particle mapping to Cartesian origin..." << endl;
    if (m_centerCoordinate.x != 0 || m_centerCoordinate.y != 0)
    {
        cout << "Failed.  Expected (0,0).  Received: (" << m_centerCoordinate.x << "," << m_centerCoordinate.y << ")" << endl;
    }
    else
    {
        cout << "Passed.  +1" << endl;
        score++;
    }

    cout << "Applying one rotation of 90 degrees about the origin..." << endl;
    Matrix initialCoords = m_A;
    rotate(M_PI / 2.0);
    bool rotationPassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++)
    {
        if (!almostEqual(m_A(0, j), -initialCoords(1, j)) || !almostEqual(m_A(1, j), initialCoords(0, j)))
        {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " << m_A(1, j) << ")" << endl;
            rotationPassed = false;
        }
    }
    if (rotationPassed)
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Applying a scale of 0.5..." << endl;
    initialCoords = m_A;
    scale(0.5);
    bool scalePassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++)
    {
        if (!almostEqual(m_A(0, j), 0.5 * initialCoords(0,j)) || !almostEqual(m_A(1, j), 0.5 * initialCoords(1, j)))
        {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " << m_A(1, j) << ")" << endl;
            scalePassed = false;
        }
    }
    if (scalePassed)
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Applying a translation of (10, 5)..." << endl;
    initialCoords = m_A;
    translate(10, 5);
    bool translatePassed = true;
    for (int j = 0; j < initialCoords.getCols(); j++)
    {
        if (!almostEqual(m_A(0, j), 10 + initialCoords(0, j)) || !almostEqual(m_A(1, j), 5 + initialCoords(1, j)))
        {
            cout << "Failed mapping: ";
            cout << "(" << initialCoords(0, j) << ", " << initialCoords(1, j) << ") ==> (" << m_A(0, j) << ", " << m_A(1, j) << ")" << endl;
            translatePassed = false;
        }
    }
    if (translatePassed)
    {
        cout << "Passed.  +1" << endl;
        score++;
    }
    else
    {
        cout << "Failed." << endl;
    }

    cout << "Score: " << score << " / 7" << endl;
}