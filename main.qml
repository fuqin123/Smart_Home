import QtQuick 2.9
import QtQuick.Window 2.0
import QtQuick.Controls 2.0

Window {
    id: home
    width: 1024
    height: 600
    visible: true
    title: qsTr("Smart_Home")
    color: "white"

    /* 窗口居中 */
    x: (Screen.width - width) / 2
    y: (Screen.height - height) / 2

    /* 颜色定义：十六进制带透明度 */
    property color textnormalColor: "black"
    property color textchangeColor: "#3b82f6"          // 主色 100 %

    property color backnormalColor: "white"
    property color backchangeColor: "#9dc0fa"
    property int currentIndex: -1 // 主色 10 % 透明度
    /* 左侧上方房间面板 */
    Rectangle {
        id: roomcontrol
        width: 200
        height: 320
        anchors.left: parent.left
        anchors.top:  parent.top

        /* 右边框 1 px 浅灰 */
        Rectangle {
            width: 1
            height: parent.height
            color: "#c0c0c0"
            anchors.right: parent.right
        }

        Column {
            id: rooombtnColumn
            anchors.left: parent.left
            anchors.top:  parent.top
            spacing: 10
            Text {
                id:title
                text: "智能家居"
                topPadding: 15
                bottomPadding: 15
                leftPadding: 25
                color: "#3b82f6"
                font.pixelSize: 25
            }
            Rectangle {
                width: 200
                height: 1
                color: "#c0c0c0"
            }
            Repeater {
                model: [
                       ["客厅","qrc:/icon/fangzi.svg"],
                       ["主卧","qrc:/icon/bed-full.svg"],
                       ["厨房","qrc:/icon/chufang.svg"],
                       ["浴室","qrc:/icon/yushi.svg"],
                       ["书房","qrc:/icon/hekriconqingjingshufang45.svg"]
                   ]

                width: parent.width

                Button {
                    id: btn
                    width: roomcontrol.width - 1
                    //按键移动
                    leftPadding: 20
                    property int btnIndex: index
                    /* 3. 背景色：选中用主色，未选中透明 */
                    background: Rectangle {
                        color: nav.currentIndex ===  btnIndex ? backchangeColor : backnormalColor
                        anchors.fill: parent
                    }

                    /* 内容区：左边放图标，右边放文字，整体仍水平居中 */
                    contentItem: Row {
                        spacing: 6               // 图标和文字间隔
                        width: parent.width
                        height: parent.height
                        anchors.verticalCenter: parent.verticalCenter

                        Image {                  // 图标
                            source: modelData[1]   // 换成自己的路径
                            width: 25
                            height: 25
                            anchors.verticalCenter: parent.verticalCenter
                            sourceSize: Qt.size(width, height)
                            fillMode: Image.PreserveAspectFit
                        }

                        Text {                   // 文字
                            text: modelData[0]
                            color: nav.currentIndex ===  btnIndex ? textchangeColor : textnormalColor
                            font.pixelSize: 18
                            anchors.verticalCenter: parent.verticalCenter
                        }
                    }

                    /* 4. 点击即选中 */
                    onClicked: nav.switchPage(btnIndex)
                }
            }
        }
    }

    /* 下方面板 */
    Column{
        anchors.left: parent.left
        anchors.top: roomcontrol.bottom
        anchors.topMargin: 1
        spacing: 10
        Rectangle {
            id: sysPanel
            width: 200
            height: 280

            Rectangle { width: 1; height: parent.height; color: "#c0c0c0"; anchors.right: parent.right }
            Rectangle { width: parent.width; height: 1; color: "#c0c0c0"; anchors.top: parent.top }

            Text {
                id: sysTitle
                text: "功能"
                topPadding: 15
                bottomPadding: 20
                leftPadding: 25
                color: "#3b82f6"
                font.pixelSize: 20
            }

            Column {
                id:funbtnColumn;
                anchors.left: parent.left
                anchors.top: sysTitle.bottom
                spacing: 10
                Repeater {
                    model:
                    [
                        [
                            "能源统计","qrc:/icon/nengyuanzhannengyuantongji.svg"
                        ],
                        [
                            "房外监控","qrc:/icon/jiankong.svg"
                        ],
                        [
                            "系统设置","qrc:/icon/shezhi.svg"
                        ]

                    ]

                    Button {
                        id: functionbtn
                        width: roomcontrol.width - 1
                        leftPadding: 35
                        property int btnIndex: index + 5
                        /* 3. 背景色：选中用主色，未选中透明 */
                        background: Rectangle {
                            color: nav.currentIndex ===  btnIndex ? backchangeColor : backnormalColor
                            anchors.fill: parent
                        }

                        /* 内容：图标 + 文字 */
                        contentItem: Row {
                            spacing: 6
                            anchors.horizontalCenter: parent.horizontalCenter
                            anchors.verticalCenter: parent.verticalCenter
                            height: 100

                            Image {
                                source: modelData[1]
                                width: 25;
                                height: 25
                                sourceSize: Qt.size(width, height)
                                fillMode: Image.PreserveAspectFit
                                anchors.verticalCenter: parent.verticalCenter
                                anchors.verticalCenterOffset: -3
                            }
                            Text {                        // 房间名
                                text: modelData[0]
                                color: nav.currentIndex === btnIndex ? textchangeColor : textnormalColor
                                font.pixelSize: 18
                                verticalAlignment: Text.AlignVCenter
                            }
                        }
                        // 点击选中，并且更改背景色
                        onClicked: nav.switchPage(btnIndex)
                    }
                }
            }
        }
    }

    Rectangle{
        id: contentArea
        height: 600
        width: 1024-200 // 内容区域的宽度
        anchors.top:parent.top
        anchors.left: roomcontrol.right
        
        // 区域替换
        Loader {
            id: pageLoader
            anchors.fill: parent
            source: nav.currentPage   // 绑定 C++ 属性的界面source属性
        }
    }
}



