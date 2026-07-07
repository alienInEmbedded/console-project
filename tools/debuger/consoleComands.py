import systemComands as system
import os
import serial
import time
state="NONE"
previousState="NONE"
debugState=False

def getConsoleState():
    string="["
    string+=state
    if debugState:
        string+=",debug"
    string+="]>"
    return string


def isConsoleComand(comand):
    return comand in consoleComands
def changeState(newState):
    global state
    global previousState
    if (changeWriter(state,newState)):
        previousState=state
        state=newState
    


def getState():
    return state



ser = None
def changeWriter(previousState,state):
    global ser
    if (state=="board" and previousState!="board"):
        try:
            ser = serial.Serial(
            port="COM3",
            baudrate=115200,
            timeout=1)
            ser.reset_input_buffer()
            time.sleep(1)
            ser.readline()
            ser.readline()  
        except Exception as e:
            print(f"Ошибка открытия порта: {e}")
            return False
    elif((state=="NONE" or state=="sim")and(ser)):
        ser.close()
        ser = None
    return True

def printHelp(_):
    print("system comands:")
    for i in system.systemsComand:
        print(i)
    print("console comands:")
    for i in consoleComands:
        print(i)

def cmdClear(_):
    os.system("cls")

def changeDebugMode(_):
    global debugState
    debugState=not debugState
  


consoleComands={
    "sim":changeState,
    "board":changeState,
    "NONE":changeState,
    "clear":cmdClear,
    "cls":cmdClear,
    "debug":changeDebugMode,
    "help":printHelp
    }