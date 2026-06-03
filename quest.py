import random
import sys

hp = int(sys.argv[1])
defense = int(sys.argv[2])

clients = ["Villager", "Child", "Fairy"]
enemies = ["Goblin", "Skeleton", "Zombie", "Wolf"]
locations = ["Cave", "Forest", "Village"]

client = random.choice(clients)
enemy = random.choice(enemies)
location = random.choice(locations)

num = random.randint(1, 5)
coin = random.randint(1, 20)

print(f"{client} gave you a new quest and you will get {coin} coins for it!")
print(f"Defeat {num} {enemy}s in the {location}.")

with open("quest.txt", "w") as f:
    f.write(f"{enemy}|{num}|{coin}")