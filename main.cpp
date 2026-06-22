#include <iostream>
#include <cmath>
#include <random>
#include <algorithm>

#include "Engine.hpp"

const int WIDTH = 1024;
const int HEIGHT = 1024;
const int NUM_AGENTS = 10000;

struct Agent
{
    float x;
    float y;

    float vx;
    float vy;

    float ax;
    float ay;
};

void setTrail(float* grid, int x, int y, float value)
{
    if (x >= 0 && x < WIDTH && y >= 0 && y < HEIGHT)
    {
        grid[y * WIDTH + x] = value;
    }
}

int main()
{
    RenderEngine engine(WIDTH, HEIGHT);

    if (!engine.init())
    {
        std::cerr << "Failed to initialize graphics engine!" << std::endl;
        return -1;
    }

    float* trailGrid = new float[WIDTH * HEIGHT]();
    Agent* agents = new Agent[NUM_AGENTS];

    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_real_distribution<float> xDist(0.0f, WIDTH - 1.0f);
    std::uniform_real_distribution<float> yDist(0.0f, HEIGHT - 1.0f);
    std::uniform_int_distribution<int> dirDist(0, 1);

    const float centerX = WIDTH / 2.0f;
    const float centerY = HEIGHT / 2.0f;

    for (int i = 0; i < NUM_AGENTS; i++)
    {
        agents[i].x = xDist(gen);
        agents[i].y = yDist(gen);

        float dx = agents[i].x - centerX;
        float dy = agents[i].y - centerY;

        float length = std::sqrt(dx * dx + dy * dy);

        if (length > 0.0f)
        {
            dx /= length;
            dy /= length;
        }

        bool clockwise = dirDist(gen);

        if (clockwise)
        {
            agents[i].vx = -dy * 2.0f;
            agents[i].vy = dx * 2.0f;
        }
        else
        {
            agents[i].vx = dy * 2.0f;
            agents[i].vy = -dx * 2.0f;
        }

        agents[i].ax = 0.0f;
        agents[i].ay = 0.0f;
    }

    while (!engine.shouldClose())
    {
        std::fill(
            trailGrid,
            trailGrid + WIDTH * HEIGHT,
            0.0f
        );

        for (int i = 0; i < NUM_AGENTS; i++)
        {
            float dx = centerX - agents[i].x;
            float dy = centerY - agents[i].y;

            float distance = std::sqrt(dx * dx + dy * dy);

            if (distance > 1.0f)
            {
                dx /= distance;
                dy /= distance;
            }

            const float gravity = 0.01f;

            agents[i].ax = dx * gravity;
            agents[i].ay = dy * gravity;

            agents[i].vx += agents[i].ax;
            agents[i].vy += agents[i].ay;

            agents[i].x += agents[i].vx;
            agents[i].y += agents[i].vy;

            if (agents[i].x < 0 ||
                agents[i].x >= WIDTH ||
                agents[i].y < 0 ||
                agents[i].y >= HEIGHT)
            {
                continue;
            }

            int gridX = static_cast<int>(agents[i].x);
            int gridY = static_cast<int>(agents[i].y);

            setTrail(
                trailGrid,
                gridX,
                gridY,
                1.0f
            );
        }

        engine.renderFrame(trailGrid);
    }

    delete[] trailGrid;
    delete[] agents;

    engine.shutdown();

    return 0;
}