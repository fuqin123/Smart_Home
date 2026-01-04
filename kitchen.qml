import QtQuick 2.0
import QtQuick.Controls 2.0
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
                text: "厨房"
                font.bold: true
                color: "black"
                font.pixelSize: 40
                anchors { left: parent.left; top: parent.top; margins: 20 }
            }
        }

        //显示功能区
        Row {
            id: showarea
            spacing: 30
            anchors.left: parent.left
            anchors.leftMargin: 20

            /* 1. 数据放数组，后续由 C++ 注入 */
            property var funData: GlobalData.kitchenData.funData

            Repeater {
                model: showarea.funData
                delegate: InfoCard {
                    radius: 8
                    iconSource: modelData.icon
                    title:      modelData.title
                    value:      modelData.value
                    iconcolor:  modelData.iconcolor
                    iconSize:   20
                }
            }
        }
        //实际功能区
        Text{
            text:"设备控制"
            font.bold: true
            font.pixelSize: 20
            anchors.left: parent.left
            anchors.leftMargin: 20
        }

        Row {
            id: showfun
            spacing: 20
            anchors.left: parent.left
            anchors.leftMargin: 20

            property var deviceData: GlobalData.kitchenData.deviceList

            Repeater {
                model: showfun.deviceData
                
                delegate: Loader {
                    sourceComponent: {
                        // 类型跳转判断
                        if (modelData.type === "SliderCard") {
                            return sliderCardComponent;
                        } else if (modelData.type === "ButtonCard") {
                            return buttonCardComponent;
                        }
                        return null;
                    }
                    
                    property var cardData: modelData
                    
                    Component {
                        id: sliderCardComponent
                        SliderCard {
                            iconSource: cardData.icon
                            iconcolor: cardData.iconcolor
                            name: cardData.name
                            roomName: "kitchen"
                            slidermap: cardData
                        }
                    }
                    
                    Component {
                        id: buttonCardComponent
                        ButtonCard {
                            iconSource: cardData.icon
                            iconcolor: cardData.iconcolor
                            lbuttontext: cardData.lbuttontext
                            rbuttontext: cardData.rbuttontext
                            centertext: cardData.centertext
                            suffix: cardData.suffix
                            name: cardData.name
                            roomName: "kitchen"
                            btnmap: cardData
                        }
                    }
                }
            }
        }
        Rectangle {            // 外层不动，负责背景
            id:sceneerae
            anchors.left: parent.left
            anchors.leftMargin: 20
            width: parent.width -40
            height: 80
            radius: 10
            Flickable {
                anchors.left: parent.left
                anchors.leftMargin: 5
                anchors.top:parent.top
                anchors.topMargin: 10
                anchors.fill: parent
                contentWidth: row.implicitWidth - 40
                clip: true
                flickableDirection: Flickable.HorizontalFlick
                Row {
                    id: row
                    spacing: 10
                    /* 1. 数据数组，后续可直接被 C++ 整体替换 */
                     property var sceneList: GlobalData.kitchenData.sceneList

                    Repeater {
                        model: row.sceneList          // 绑定数组
                        SceneCard {
                            scenctext:  modelData.text
                            iconSource: modelData.icon
                            colorbtn:   modelData.color
                            scenestatus: modelData
                            roomName: "kitchen"
                        }
                    }
                    Item { width: 35; height: 1; opacity: 0 }
                }
            }
        }
        //实际功能区
        Text{
            text:"设备控制"
            font.bold: true
            font.pixelSize: 20
            anchors.left: parent.left
            anchors.leftMargin: 20
        }

        //显示功能区
        Row {
            id: shortcutbtn
            spacing: 30
            anchors.left: parent.left
            anchors.leftMargin: 20
            Repeater {
                model: [{name: "用餐" }, {name: "提醒" }, {name: "设置" }]
                delegate: ShortcutBtn{
                    name:modelData.name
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
