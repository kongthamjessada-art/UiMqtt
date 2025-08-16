# -*- coding: utf-8 -*-

################################################################################
## Form generated from reading UI file 'gui.ui'
##
## Created by: Qt User Interface Compiler version 6.9.1
##
## WARNING! All changes made in this file will be lost when recompiling UI file!
################################################################################

from PySide6.QtCore import (QCoreApplication, QDate, QDateTime, QLocale,
    QMetaObject, QObject, QPoint, QRect,
    QSize, QTime, QUrl, Qt)
from PySide6.QtGui import (QBrush, QColor, QConicalGradient, QCursor,
    QFont, QFontDatabase, QGradient, QIcon,
    QImage, QKeySequence, QLinearGradient, QPainter,
    QPalette, QPixmap, QRadialGradient, QTransform)
from PySide6.QtWidgets import (QApplication, QLineEdit, QPushButton, QSizePolicy,
    QTextBrowser, QWidget)

class Ui_Form(object):
    def setupUi(self, Form):
        if not Form.objectName():
            Form.setObjectName(u"Form")
        Form.resize(197, 481)
        self.input = QLineEdit(Form)
        self.input.setObjectName(u"input")
        self.input.setGeometry(QRect(20, 50, 151, 31))
        self.button = QPushButton(Form)
        self.button.setObjectName(u"button")
        self.button.setGeometry(QRect(20, 100, 151, 31))
        self.button2 = QPushButton(Form)
        self.button2.setObjectName(u"button2")
        self.button2.setGeometry(QRect(20, 150, 151, 31))
        self.textBrowser = QTextBrowser(Form)
        self.textBrowser.setObjectName(u"textBrowser")
        self.textBrowser.setGeometry(QRect(10, 240, 171, 192))
        self.buttonRead = QPushButton(Form)
        self.buttonRead.setObjectName(u"buttonRead")
        self.buttonRead.setGeometry(QRect(24, 190, 141, 41))

        self.retranslateUi(Form)

        QMetaObject.connectSlotsByName(Form)
    # setupUi

    def retranslateUi(self, Form):
        Form.setWindowTitle(QCoreApplication.translate("Form", u"Form", None))
        self.button.setText(QCoreApplication.translate("Form", u"ON", None))
        self.button2.setText(QCoreApplication.translate("Form", u"OFF", None))
        self.buttonRead.setText(QCoreApplication.translate("Form", u"Read", None))
    # retranslateUi

