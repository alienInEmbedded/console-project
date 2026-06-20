import consoleComands as console
import writeComands as writer
import readInfos as reader
import time

def isSystemComand(comand):
    return comand in systemsComand

def getHello(comand):
    writer.writeComand(comand)
    for i in range(100):
        info=reader.readInfo()
        if info:
            print(info)
            break
        time.sleep(0.01)
    with open("../simulator/info.txt","w") as file:
        pass

def write(comand):
    writer.writeComand(comand)

def printState(comand):
    startTime=time.time()
    writer.writeComand(comand)
    info=None
    if(console.state=="board"):
        while(info!="END"):
            if(time.time()-startTime>2):
                print("error")
                break
            info=reader.readInfo()
            if info:
                if(info!="END"):
                    print(info)
            time.sleep(0.01)
    if(console.state=="sim"):    
        while True:
            lines=reader.readAllInfo()
            if "END" in lines:
                for line in lines:
                    if line!="END":
                        print(line)
                break
            if time.time()-startTime > 2:
                print("error")
                return
            time.sleep(0.01)
        with open("../simulator/info.txt","w") as file:
            pass
        
        

systemsComand={
    "hello":getHello,
    "reset":write,
    "restart":write,
    "debug":write,
    "state":printState,
    "status":printState,
    "next":write,
    "right":write,
    "left":write,
    "up":write,
    "down":write
}