import serial
import time
import consoleComands as console
def readInfo():
    if (console.getState()=="sim"):
        with open("../simulator/info.txt","r") as file:
            return file.readline().strip()
    elif (console.getState()=="board"):
        return console.ser.readline().decode("utf-8",errors="ignore").strip()
    
def readAllInfo():
    with open("../simulator/info.txt","r") as file:
        return [line.strip() for line in file]