import consoleComands as console
import systemComands as system
import writeComands as writer
while True:
    consoleMode=console.getConsoleState()
    comand=input(consoleMode)
    if (comand=="exit"):
        break
    elif(console.isConsoleComand(comand) and system.isSystemComand(comand)):
        console.consoleComands[comand](comand)
        system.systemsComand[comand](comand)
    elif(console.isConsoleComand(comand)):
        console.consoleComands[comand](comand)
    elif(system.isSystemComand(comand)):
        system.systemsComand[comand](comand)
    else:
        print("команда не распознана")
