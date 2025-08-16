import sys
import paho.mqtt.client as mqtt
from PyQt6 import  QtCore, QtGui,QtWidgets
from PyQt6 import uic
from PySide6.QtWidgets import (QApplication, QLineEdit, QPushButton, QSizePolicy,QTextBrowser, QWidget)

# mqtt config
MQTT_BROKER ="mqtt-dashboard.com"
TOPIC_CTRL ="esp8266/control"
TOPIC_TEMP="esp8266/dht22/temp"

temperature = 0

client= mqtt.Client()

def on_connect(client, userdata, flags, rc, properties=None):
    print("connect to MQTT Broker")
    client.subscribe(TOPIC_TEMP)

def on_message(client,userdata,msg):
    global temperature
    if msg.topic==TOPIC_TEMP:
        try:
            temperature=float(msg.payload.decode())
        except:
            pass

client.on_connect = on_connect
client.on_message = on_message
client.connect(MQTT_BROKER,1883)
client.loop_start()

class MainWindow(QtWidgets.QMainWindow):
    def __init__(self):
        super().__init__()
        uic.loadUi('gui.ui',self)
        self.setWindowTitle('MYapp')
        self.input.setText("")
        self.button.clicked.connect(lambda:self.send_comand("ON"))
        self.button2.clicked.connect(lambda:self.send_comand("OFF"))
        self.buttonRead.clicked.connect(self.update_data)

    def send_comand(self,cmd):
        client.publish(TOPIC_CTRL,cmd)
        print(f"Sent command:{cmd}")

    def update_data(self):
        global temperature
        self.textBrowser.setText(f"Temp:{temperature} C")



if __name__=='__main__':
    app = QtWidgets.QApplication(sys.argv)
    myApp = MainWindow()
    myApp.show()

    try:
        sys.exit(app.exec())
    except SystemExit:
        print('close window..')