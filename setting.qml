import QtQuick 2.12
import QtQuick.Controls 2.12
import App 1.0

Rectangle {
    anchors.fill: parent
    color: "#F1F8FD"

    Column {
        height: parent.height
        spacing: 30
        anchors.fill: parent
        /* 第 1 行：标题栏 */
        Rectangle {
            width: parent.width
            height: 60
            color: "transparent"
            Text {
                id: title
                text: "系统设置信息"
                font.bold: true
                color: "black"
                font.pixelSize: 40
                anchors { left: parent.left; top: parent.top; margins: 20 }
            }
        }

        // mqtt连接信息区
        Rectangle {
            id: mqttarea
            width: parent.width -40
            anchors.left: parent.left
            anchors.leftMargin: 20
            height: 300
            radius: 18
            color: "#ffffff"
            border.color: "#e0e0e0"; border.width: 1.5

            Column{
                height: parent.height
                spacing: 10
                anchors.fill: parent      // mqtt连接设置
                anchors { left: parent.left; top: parent.top;right: parent.right; margins: 25 }
                Rectangle{
                    width: parent.width
                    height: 60
                    color: "transparent"
                    Text{
                        text: "MQTT连接设置"
                        font.bold: true
                        color: "black"
                        font.pixelSize: 25
                    }
                }
                Row{
                    width:parent.width
                    height: 80
                    spacing: 130
                    Information{
                        title: "MQTT服务器地址"
                        value: "mqtt.iothub.aliyuncs.com"
                    }
                    Information{
                        title: "端口"
                        value: "1883"
                    }

                }
                Row{
                    width:parent.width
                    height: 80
                    spacing: 130
                    Information{
                        title: "用户名"
                        value: "Home&k29t59WQD9n"
                    }
                    Information{
                        title: "密码"
                        value: "123456789"
                    }
                }
            }
        }
    }

    /* 时间区*/
    Row {
        spacing: 8
        anchors.right: parent.right
        anchors.top: parent.top
        anchors.rightMargin: 20
        anchors.topMargin: 30
        height: 20
        Image {
            id: image
            source: "qrc:/icon/rili.svg"
            sourceSize: Qt.size(30, 30)
            fillMode: Image.PreserveAspectFit
            anchors.verticalCenter: parent.verticalCenter
            anchors.verticalCenterOffset: -0
        }

        Text {
            id: timeLabel
            font.pixelSize: 20
            text: Qt.formatDateTime(new Date(), "yyyy-MM-dd hh:mm:ss")
            //时间内置函数
            Timer {
                interval: 1000; running: true; repeat: true
                onTriggered: timeLabel.text = Qt.formatDateTime(new Date(), "yyyy-MM-dd hh:mm:ss")
            }
        }
    }
}
