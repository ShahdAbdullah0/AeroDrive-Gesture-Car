
from controller import Robot, Keyboard

robot = Robot()
timestep = int(robot.getBasicTimeStep())

# ==============================
# 1. Emitter Configuration
# ==============================

emitter = robot.getDevice("emitter")

keyboard = Keyboard()
keyboard.enable(timestep)

# ==============================
# 2. Speed Configuration
# ==============================
speed = 5

# ==============================
# 3. Command Mapping
# ==============================

commands = {
    ord('W'): 3,
    ord('w'): 3,

    ord('Q'): 2,
    ord('q'): 2,

    ord('E'): 4,
    ord('e'): 4,

    ord('A'): 1,
    ord('a'): 1,

    ord('D'): 5,
    ord('d'): 5,

    ord('Z'): 8,
    ord('z'): 8,

    ord('C'): 6,
    ord('c'): 6,

    ord('S'): 7,
    ord('s'): 7
}

# ==============================
# 4. Main Loop
# ==============================

while robot.step(timestep) != -1:

    key = keyboard.getKey()

    cmd = 0

    # Select speed level

    if ord('1') <= key <= ord('5'):
        speed = key - ord('0')

    # Select movement command

    if key in commands:
        cmd = commands[key]

    # Emergency Stop

    elif key == ord(' '):
        cmd = 0
        speed = 0

    # Restore default speed after stop
    if cmd == 0 and speed == 0:
        speed = 3

    # ==============================
    # 5. Send Packet
    # ==============================

    message = f"{cmd},{speed}"

    emitter.send(message.encode("utf-8"))

    print("Sent -> Cmd:", cmd, "| Speed:", speed)
