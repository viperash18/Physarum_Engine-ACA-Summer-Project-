#include <iostream>
#include <cmath>
#include <random>
#include <algorithm>

#include "Engine.hpp"

const int WIDTH = 1024;
const int HEIGHT = 1024;
const int NUM_AGENTS = 10000;

const float PI = 3.14159265359f;

std::mt19937 rng(std::random_device{}());

struct Agent
{
    float x;
    float y;
    float angle;

    float speed;
    float turnAngle;
    float sensorAngleOffset;
    float sensorDistance;

    void senseAndSteer(const float* readGrid)
    {
        float sensorAngleLeft = angle + sensorAngleOffset;
        float sensorAngleForward = angle;
        float sensorAngleRight = angle - sensorAngleOffset;

        int leftX =
            static_cast<int>(
                x + sensorDistance * std::cos(sensorAngleLeft)
            );

        int leftY =
            static_cast<int>(
                y + sensorDistance * std::sin(sensorAngleLeft)
            );

        int forwardX =
            static_cast<int>(
                x + sensorDistance * std::cos(sensorAngleForward)
            );

        int forwardY =
            static_cast<int>(
                y + sensorDistance * std::sin(sensorAngleForward)
            );

        int rightX =
            static_cast<int>(
                x + sensorDistance * std::cos(sensorAngleRight)
            );

        int rightY =
            static_cast<int>(
                y + sensorDistance * std::sin(sensorAngleRight)
            );

        auto readSensor =
            [&](int sx, int sy)
            {
                if (
                    sx < 0 ||
                    sx >= WIDTH ||
                    sy < 0 ||
                    sy >= HEIGHT
                )
                {
                    return -10.0f;
                }

                return readGrid[
                    sy * WIDTH + sx
                ];
            };

        float weightL = readSensor(leftX, leftY);
        float weightF = readSensor(forwardX, forwardY);
        float weightR = readSensor(rightX, rightY);

        std::uniform_int_distribution<int> randomTurn(0, 1);

        if (
            weightF > weightL &&
            weightF > weightR
        )
        {
        }
        else if (
            weightF < weightL &&
            weightF < weightR
        )
        {
            if (randomTurn(rng))
            {
                angle += turnAngle;
            }
            else
            {
                angle -= turnAngle;
            }
        }
        else if (weightL > weightR)
        {
            angle += turnAngle;
        }
        else if (weightR > weightL)
        {
            angle -= turnAngle;
        }
        else
        {
            if (randomTurn(rng))
            {
                angle += turnAngle;
            }
            else
            {
                angle -= turnAngle;
            }
        }
    }
};

void depositTrail(
    float* grid,
    int x,
    int y,
    float value
)
{
    if (
        x >= 0 &&
        x < WIDTH &&
        y >= 0 &&
        y < HEIGHT
    )
    {
        grid[
            y * WIDTH + x
        ] = value;
    }
}

int main()
{
    RenderEngine engine(
        WIDTH,
        HEIGHT
    );

    if (!engine.init())
    {
        std::cerr
            << "Failed to initialize graphics engine!"
            << std::endl;

        return -1;
    }

    float* readGrid =
        new float[
            WIDTH * HEIGHT
        ]();

    float* writeGrid =
        new float[
            WIDTH * HEIGHT
        ]();

    Agent* agents =
        new Agent[
            NUM_AGENTS
        ];

    std::uniform_real_distribution<float>
        xDist(
            0.0f,
            WIDTH - 1.0f
        );

    std::uniform_real_distribution<float>
        yDist(
            0.0f,
            HEIGHT - 1.0f
        );

    std::uniform_real_distribution<float>
        angleDist(
            0.0f,
            2.0f * PI
        );

    std::uniform_real_distribution<float>
        speedDist(
            1.0f,
            3.0f
        );

    for (
        int i = 0;
        i < NUM_AGENTS;
        i++
    )
    {
        agents[i].x = xDist(rng);
        agents[i].y = yDist(rng);

        agents[i].angle =
            angleDist(rng);

        agents[i].speed =
            speedDist(rng);

        agents[i].turnAngle =
            PI / 10.0f;

        agents[i].sensorAngleOffset =
            PI / 3.0f;

        agents[i].sensorDistance =
            20.0f;
    }

    while (
        !engine.shouldClose()
    )
    {
        for (
            int y = 0;
            y < HEIGHT;
            y++
        )
        {
            for (
                int x = 0;
                x < WIDTH;
                x++
            )
            {
                float sum = 0.0f;

                for (
                    int oy = -1;
                    oy <= 1;
                    oy++
                )
                {
                    for (
                        int ox = -1;
                        ox <= 1;
                        ox++
                    )
                    {
                        int nx = x + ox;
                        int ny = y + oy;

                        if (
                            nx >= 0 &&
                            nx < WIDTH &&
                            ny >= 0 &&
                            ny < HEIGHT
                        )
                        {
                            sum += readGrid[
                                ny * WIDTH + nx
                            ];
                        }
                    }
                }

                float averageBlur =
                    sum / 9.0f;

                float decayFactor =
                    0.99f;

                writeGrid[
                    y * WIDTH + x
                ] =
                    averageBlur *
                    decayFactor;
            }
        }

        for (
            int i = 0;
            i < NUM_AGENTS;
            i++
        )
        {
            agents[i].senseAndSteer(
                readGrid
            );

            agents[i].x +=
                std::cos(
                    agents[i].angle
                ) *
                agents[i].speed;

            agents[i].y +=
                std::sin(
                    agents[i].angle
                ) *
                agents[i].speed;

            if (
                agents[i].x < 0
            )
            {
                agents[i].x = 0;
                agents[i].angle = PI - agents[i].angle;
            }

            if (
                agents[i].x >= WIDTH
            )
            {
                agents[i].x =
                    WIDTH - 1;

                agents[i].angle =
                    PI - agents[i].angle;
            }

            if (
                agents[i].y < 0
            )
            {
                agents[i].y = 0;
                agents[i].angle =
                    -agents[i].angle;
            }

            if (
                agents[i].y >= HEIGHT
            )
            {
                agents[i].y =
                    HEIGHT - 1;

                agents[i].angle =
                    -agents[i].angle;
            }

            depositTrail(
                writeGrid,
                static_cast<int>(
                    agents[i].x
                ),
                static_cast<int>(
                    agents[i].y
                ),
                1.0f
            );
        }

        engine.renderFrame(
            writeGrid
        );

        float* temp =
            readGrid;

        readGrid =
            writeGrid;

        writeGrid =
            temp;
    }

    delete[] readGrid;
    delete[] writeGrid;
    delete[] agents;

    engine.shutdown();

    return 0;
}