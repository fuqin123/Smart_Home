import QtQuick 2.0
import QtQuick.Controls 2.0
import App 1.0
Rectangle {
    id: root
    width: 180
    height: 110
    color: "white"
    radius: 8

    /* ---------- 公共属性 ---------- */
    property alias iconSource: iconImg.source
    property string name: ""
    property int txtsize: 12
    property int spacingAfterIcon: 10
    property real value: 0
    property real minValue: 0
    property real maxValue: 100
    property int decimals: 0
    property string suffix: ""
    property bool isOn: false
    property string iconcolor: ""
    property color normalColor: "white"
    property color hitColor: "#3B82F6"
    property color lbackColor: "white"
    property color rbackColor: "white"
    property string lbuttontext: ""
    property string rbuttontext: ""
    property string roomName: ""
    property int centertext: 0  // 添加这个属性
    property var btnmap: ({})
    /* ---------- 主布局 ---------- */
    Column {
        anchors.fill: parent
        anchors.margins: 10
        spacing: 5

        /* 顶部一行：图标 + 文字 + 开关 */
        Row {
            id: topeare
            spacing: 5
            width: parent.width
            height: 40

            /* 图标背景 */
            Rectangle {
                id: iconRect
                width: 40; height: 40
                color: iconcolor
                radius: 5
                Image {
                    id: iconImg
                    sourceSize: Qt.size(30, 30)
                    fillMode: Image.PreserveAspectFit
                    anchors.centerIn: parent
                }
            }

            /* 文字 */
            Text {
                id: led
                text: name
                font.pixelSize: root.txtsize
                verticalAlignment: Text.AlignVCenter
                height: parent.height          // 让文字垂直居中
            }

            /* 弹簧：把开关挤到最右边 */
            /* 3. 弹簧：吃掉剩余空间，把开关挤到最右边 */
            Item {
                width: topeare.width - iconRect.width - led.width - 50 - 3*topeare.spacing
                height: 1
            }

            /* 开关 */
            Switch {
                id: ledswitch
                width: 50; height: 20
                property bool backendChecked: btnmap.isOn || false
                property bool userPressed: false

                Component.onCompleted: checked = backendChecked

                /* 后端→UI，单向 */
                onBackendCheckedChanged: {
                    if (!userPressed && checked !== backendChecked)
                        checked = backendChecked
                }
                onPressedChanged: {
                    userPressed = pressed
                    //console.log("[Switch] pressed:", userPressed)
                }

                /* 翻转后立即启动单次 Timer，动画结束后写回 */
                onToggled : {      
                    timer.userValue = checked
                    timer.start()
                    //console.log("[TIMER] started")
                }

                /* 500 ms 动画结束后真正回写 */
                Timer {
                    id: timer
                    interval: 500
                    property bool userValue: false
                    onTriggered: {
                        //console.log("[Timer] write back", userValue)   // 调试口
                        btnmap.isOn = userValue
                        GlobalData.updateDevicedata(roomName, btnmap)
                    }
                }

                background: Rectangle {
                    anchors.fill: parent
                    radius: parent.width / 2
                    color: ledswitch.checked ? "#FF25ECA6" : "#FFC5C1C1"
                    border.width: 1
                    border.color: "gray"
                }
                indicator: Rectangle {
                    anchors.verticalCenter: parent.verticalCenter
                    x: ledswitch.checked ? (parent.width - width - border.width - 4) : border.width + 4
                    width: parent.height - 4
                    height: parent.height - 4
                    radius: (parent.height - 4) / 2
                    color: "white"
                    border.width: 1
                    border.color: "gray"
                    Behavior on x { NumberAnimation { duration: 500; easing.type: Easing.OutBack } }
                }
            }
        }
    }

    /* ---------- 下方三个元素 ---------- */
    Text {
        id: centerText
        text: root.btnmap.centertext + suffix
        font.pixelSize: 16
        color: "black"
        anchors.bottom: parent.bottom
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottomMargin: 25
    }

    /* 左按钮 */
    Button {
        anchors.left: parent.left
        anchors.bottom: parent.bottom
        anchors.leftMargin: 10
        anchors.bottomMargin: 15
        width: 30; height: 30
        background: Rectangle {
            radius: 15
            color: root.lbackColor
            border.color: "#D4D8DD"
            border.width: 1
        }
        contentItem: Text {
            text: lbuttontext
            color: "black"
            font.pixelSize: 14
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        onPressed:  lbackColor = hitColor
        onReleased: {
            lbackColor = normalColor
            root.centertext -= 1  // 修改 centertext 属性
            // 同时更新 btnmap（如果需要）
            if (root.btnmap) {
                root.btnmap.centertext = root.centertext
            }
            // 发送信号更新全局数据
            GlobalData.updateDevicedata(root.roomName, root.btnmap)
            //console.log("当前中心文字:", root.centertext)
        }
    }

    /* 右按钮 */
    Button {
        anchors.right: parent.right
        anchors.bottom: parent.bottom
        anchors.rightMargin: 10
        anchors.bottomMargin: 15
        width: 30; height: 30
        background: Rectangle {
            radius: 15
            color: root.rbackColor
            border.color: "#D4D8DD"
            border.width: 1
        }
        contentItem: Text {
            text: rbuttontext
            color: "black"
            font.pixelSize: 12
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
        onPressed:  rbackColor = hitColor
        onReleased: {
            rbackColor = normalColor
            root.centertext += 1  // 修改 centertext 属性
            // 同时更新 btnmap（如果需要）
            if (root.btnmap) {
                root.btnmap.centertext = root.centertext
            }
            // 发送信号更新全局数据
            GlobalData.updateDevicedata(root.roomName, root.btnmap)
            //console.log("当前中心文字:", root.centertext)
        }
    }
}
