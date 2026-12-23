
from controller import Robot

robot = Robot()
timestep = int(robot.getBasicTimeStep())

# ==============================
# 1. Motors Configuration
# ==============================

motor_names = [
    "front_left_wheel",
    "front_right_wheel",
    "rear_left_wheel",
    "rear_right_wheel"
]

motors = []

for name in motor_names:

    motor = robot.getDevice(name)

    motor.setPosition(float('inf'))
    motor.setVelocity(0)

    motors.append(motor)

# ==============================
# 2. Receiver Configuration
# ==============================

receiver = robot.getDevice("receiver")
receiver.enable(timestep)

# ==============================
# 3. Speed Configuration
# ==============================

MAX_SPEED = 4.0

left_speed = 0.0
right_speed = 0.0

last_signal_time = robot.getTime()

SIGNAL_TIMEOUT = 0.5

# ==============================
# 4. Apply Command and Speed
# ==============================

def apply_command_and_speed(cmd, speed):

    global left_speed, right_speed

    # Same speed limitation as Arduino

    speed = max(0, min(5, speed))

    left_speed = 0.0
    right_speed = 0.0

    if cmd == 0 or speed == 0:
        return

    # Same base duty calculation as Arduino

    base_duty = speed * 20
    quarter_duty = base_duty / 4

    # Convert duty percentage to Webots velocity

    base = (base_duty / 100.0) * MAX_SPEED
    quarter = (quarter_duty / 100.0) * MAX_SPEED

    # Same eight movement commands as Arduino

    if cmd == 1:
        # Turn Left

        left_speed = -base
        right_speed = base

    elif cmd == 2:
        # Forward Left

        left_speed = quarter
        right_speed = base

    elif cmd == 3:
        # Forward

        left_speed = base
        right_speed = base

    elif cmd == 4:
        # Forward Right

        left_speed = base
        right_speed = quarter

    elif cmd == 5:
        # Turn Right

        left_speed = base
        right_speed = -base

    elif cmd == 6:
        # Reverse Right

        left_speed = -base
        right_speed = -quarter

    elif cmd == 7:
        # Backward

        left_speed = -base
        right_speed = -base

    elif cmd == 8:
        # Reverse Left

        left_speed = -quarter
        right_speed = -base

    else:
        # Invalid command

        left_speed = 0.0
        right_speed = 0.0

# ==============================
# 5. Main Loop
# ==============================

while robot.step(timestep) != -1:

    got_packet = False

    # Receive Data

    while receiver.getQueueLength() > 0:

        message = receiver.getString()

        try:

            cmd_raw, speed_raw = map(int, message.split(","))

            if 0 <= cmd_raw <= 8 and 0 <= speed_raw <= 5:

                apply_command_and_speed(cmd_raw, speed_raw)

                last_signal_time = robot.getTime()
                got_packet = True

                print(
                    "Received -> Cmd:",
                    cmd_raw,
                    "| Speed:",
                    speed_raw
                )

            else:

                print("Invalid command or speed:", message)

        except ValueError:

            print("Invalid message:", message)

        receiver.nextPacket()

    # ==============================
    # 6. Failsafe
    # ==============================

    if robot.getTime() - last_signal_time > SIGNAL_TIMEOUT:

        left_speed = 0.0
        right_speed = 0.0

    # ==============================
    # 7. Apply Motor Speeds
    # ==============================

    motors[0].setVelocity(left_speed)
    motors[1].setVelocity(right_speed)

    motors[2].setVelocity(left_speed)
    motors[3].setVelocity(right_speed)
