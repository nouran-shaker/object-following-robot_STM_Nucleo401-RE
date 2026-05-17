#include "mbed.h"

// =====================================================
// HC-SR04 Connections
// TRIG -> PA_0
// ECHO -> PA_1
// =====================================================

DigitalOut trig(PA_0);
InterruptIn echo(PA_1);

Timer ultrasonic_timer;

// =====================================================
// Motor Driver Connections
// =====================================================

// Motor A
DigitalOut IN1(PB_0);
DigitalOut IN2(PB_1);

// Motor B
DigitalOut IN3(PB_2);
DigitalOut IN4(PB_12);

// PWM Speed Control
PwmOut ENA(PA_8);
PwmOut ENB(PA_9);

// =====================================================
// Global Variables
// =====================================================

volatile float robot_distance = 0.0f;

// =====================================================
// Echo Rising Edge Interrupt
// =====================================================

void echo_rise()
{
    ultrasonic_timer.reset();
    ultrasonic_timer.start();
}

// =====================================================
// Echo Falling Edge Interrupt
// =====================================================

void echo_fall()
{
    ultrasonic_timer.stop();

    // Convert nanoseconds to microseconds
    float duration =
        ultrasonic_timer.elapsed_time().count() / 1000.0f;

    // Distance calculation
    robot_distance =
        (duration * 0.0343f) / 2.0f;
}

// =====================================================
// Ultrasonic Trigger Function
// =====================================================

void trigger_sensor()
{
    trig = 0;
    wait_us(2);

    trig = 1;
    wait_us(10);

    trig = 0;
}

// =====================================================
// Motor Functions
// =====================================================

void Motor_Forward()
{
    // Motor A
    IN1 = 1;
    IN2 = 0;

    // Motor B
    IN3 = 1;
    IN4 = 0;
}

void Motor_Backward()
{
    // Motor A
    IN1 = 0;
    IN2 = 1;

    // Motor B
    IN3 = 0;
    IN4 = 1;
}

void Motor_Stop()
{
    // Motor A
    IN1 = 0;
    IN2 = 0;

    // Motor B
    IN3 = 0;
    IN4 = 0;
}

// =====================================================
// Main Function
// =====================================================

int main()
{
    printf("\n\r");
    printf("=================================\n\r");
    printf(" Object Following Robot Started \n\r");
    printf("=================================\n\r");

    // =========================================
    // PWM Configuration
    // =========================================

    // 1 ms PWM period
    ENA.period_ms(1);
    ENB.period_ms(1);

    // Motor speed (70%)
    ENA.write(0.7f);
    ENB.write(0.7f);

    // =========================================
    // Interrupt Configuration
    // =========================================

    echo.rise(&echo_rise);
    echo.fall(&echo_fall);

    // =========================================
    // Main Loop
    // =========================================

    while (true)
    {
        // Trigger ultrasonic sensor
        trigger_sensor();

        // Print distance
        printf("Distance = %.2f cm\n\r",
               robot_distance);

        // =====================================
        // Robot Control Logic
        // =====================================

        if (robot_distance > 20.0f)
        {
            Motor_Forward();

            printf("Robot Moving Forward\n\r");
        }
        else if (robot_distance >= 10.0f &&
                 robot_distance <= 20.0f)
        {
            Motor_Stop();

            printf("Safe Distance - Robot Stopped\n\r");
        }
        else if (robot_distance < 10.0f)
        {
            Motor_Stop();

            printf("Emergency Stop\n\r");
        }

        // Small delay
        ThisThread::sleep_for(100ms);
    }
}