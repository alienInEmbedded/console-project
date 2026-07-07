import serial
import time
import consoleComands as console
def writeComand(comand):
    if (console.getState()=="board"):
        console.ser.write(comand.encode())
    elif(console.getState()=="sim"):
        with open("../simulator/comands.txt","w") as file:
            file.write(comand+"\n") 
    else:
        print("выберите куда посылать команду")







