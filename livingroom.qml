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
        anchors.bottom: weatherarea.top
        /* 第 1 行：标题栏 */
        Rectangle {
            width: parent.width
            height: 60
            color: "transparent"
            Text {
                id: title
                text: "客厅"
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
            property var funData: GlobalData.livingroomData.funData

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
            property var deviceData: GlobalData.livingroomData.deviceList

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
                            roomName: "livingroom"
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
                            roomName: "livingroom"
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
            border.color: "#e0e0e0"; border.width: 1.5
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
                     property var sceneList: GlobalData.livingroomData.sceneList

                    Repeater {
                        model: row.sceneList          // 绑定数组
                        SceneCard {
                            scenctext:  modelData.text
                            iconSource: modelData.icon
                            colorbtn:   modelData.color
                            scenestatus: modelData
                            roomName: "livingroom"
                        }
                    }
                    Item { width: 35; height: 1; opacity: 0 }
                }
            }
        }
    }

    //天气区域
    Rectangle {
        id: weatherarea
        width: parent.width -40
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.bottomMargin: 40
        anchors.leftMargin: 20
        height: 80
        radius: 18
        color: "#ffffff"
        border.color: "#e0e0e0"; border.width: 1.5
        // 从 C++ 注册的单例对象
        property var weather: WeatherHelper.weather
        property var notice: WeatherHelper.notice
        property var area: WeatherHelper.area
        property var quality: WeatherHelper.quality

        Row {
            anchors.left: parent.left; anchors.top: parent.top
            anchors.margins: 12; spacing: 15

            /* 图标 */
            //Text { font.pixelSize: 40; text: "qrc:/icon/tianqi.svg" }
            Image {
                id: iconImg
                height: 50
                width: 50
                source: "qrc:/icon/tianqi.svg"
            }
            /* 温度+描述 */
            Column {
                spacing: 2
                Text { font.pixelSize: 24; font.bold: true; text: weatherarea.weather}
                Text { font.pixelSize: 12; color: "#666666"; text: "空气质量：" + weatherarea.quality + " " + weatherarea.notice }
            }

            //Item { width: parent.width - weatherCol.width - iconCol.width - 40; height: 1 }

            /* 右侧 位置+时间 */
            Column {
                id: weatherCol
                spacing: 2
                Text { font.pixelSize: 12; color: "#666666"; text: weatherarea.area }
                //Text { font.pixelSize: 10; color: "#9aa0a6"; text: "更新 09:30" }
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
