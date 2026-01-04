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
    property string roomName: ""
    property int centertext: 0  // 添加这个属性
    property var slidermap: ({})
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

            Text {
                id: led
                text: name
                font.pixelSize: root.txtsize
                verticalAlignment: Text.AlignVCenter
                height: parent.height
            }

            /* 3. 弹簧：吃掉剩余空间，把开关挤到最右边 */
            Item {
                width: topeare.width - iconRect.width - led.width - 50 - 3*topeare.spacing
                height: 1
            }

            Switch {
                id: ledswitch
                width: 50; height: 20
                property bool backendChecked: slidermap.isOn || false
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
                        slidermap.isOn = userValue
                        GlobalData.updateDevicedata(roomName, slidermap)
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

    /* ---------- 下方文字 + 滑块 ---------- */
    Text {
        text: name
        font.pixelSize: 10
        anchors.bottom: parent.bottom
        anchors.left: parent.left
        anchors.bottomMargin: 30
        anchors.leftMargin: 10
    }

    Text {
        text: Math.round(customSlider.value) + "%"
        font.pixelSize: 10
        anchors.bottom: parent.bottom
        anchors.right: parent.right
        anchors.bottomMargin: 30
        anchors.rightMargin: 10
    }

    Slider {
        id: customSlider
        width: parent.width - 20
        anchors.horizontalCenter: parent.horizontalCenter
        anchors.bottom: parent.bottom
        anchors.bottomMargin: 10
        height: 20
        from: 0
        to: 100
        // 1. 临时保存“真实数据源”
        property real backendValue: slidermap.centertext || 0

        // 2. 初始同步
        Component.onCompleted: value = backendValue

        // 3. 拖动时脱离后端，松手后再写回
        onPressedChanged: {
            if (pressed) {
                // 按下瞬间把当前后端值同步到滑块，避免突变
                value = backendValue
            } else {
                // 松手瞬间把最终结果写回数据源
                var v = Math.round(value)
                slidermap.centertext = v
                GlobalData.updateDevicedata(roomName, slidermap)
            }
        }

        // 4. 后端数据变化**且滑块未被按住**时，才刷新滑块
        onBackendValueChanged: {
            if (!pressed) 
                value = backendValue
        }

        background: Rectangle {
            x: customSlider.leftPadding
            y: customSlider.topPadding + customSlider.availableHeight / 2 - height / 2
            width: customSlider.availableWidth
            height: 8
            radius: 5
            color: "#E5E7EB"

            Rectangle {
                width: customSlider.visualPosition * parent.width
                height: parent.height
                color: "#3B82F6"
                radius: 5
            }
        }

        handle: Rectangle {
            x: customSlider.leftPadding + customSlider.visualPosition * (customSlider.availableWidth - width)
            y: customSlider.topPadding + customSlider.availableHeight / 2 - height / 2
            width: 20
            height: 20
            radius: 10
            color: customSlider.pressed ? "#13a333" : "#ecf0f1"
            border.color: "#3B82F6"
            border.width: 2
            Behavior on color { ColorAnimation { duration: 100 } }
        }
    }
}
