import QtQuick 2.15
import QtQuick.Layouts 1.15

Column {
    id: root
    property int titlePixelSize: 20
    property int rowSpacing: 12          // 设备行间距
    property int deviceIconSize: 20
    property int deviceIconRect: 40
    property int groupSpacing: 15        // 标题与第一行间距

    spacing: groupSpacing
    width: parent.width                  // 让外部决定总宽

    // 1. 标题
    Text {
        text: "设备控制"
        font.bold: true
        font.pixelSize: root.titlePixelSize
    }

    // 2. 设备列表
    Column {
        spacing: root.rowSpacing
        width: parent.width

        DeviceRow {
            iconSource: "qrc:/icon/dengpao.svg"
            name: "主灯"
            value: "24℃"
        }
        DeviceRow {
            iconSource: "qrc:/icon/light.svg"
            name: "主灯"
            value: "日"
        }
        DeviceRow {
            iconSource: "qrc:/icon/curtain.svg"
            name: "窗帘"
            value: "开合度 60%"
        }
        DeviceRow {
            iconSource: "qrc:/icon/speaker.svg"
            name: "音响"
            value: ""
        }
        DeviceRow {
            iconSource: "qrc:/icon/brightness.svg"
            name: "亮度"
            value: "51%"
        }
    }

    /* 可复用的单行设备组件 -------------------- */
    component DeviceRow: RowLayout {
        property alias iconSource: iconImg.source
        property string name
        property string value
        spacing: 12
        Layout.fillWidth: true
        height: 40

        Rectangle {   // 图标底
            width: root.deviceIconRect
            height: root.deviceIconRect
            color: "#ffffff"
            radius: 5
            Image {
                id: iconImg
                sourceSize: Qt.size(root.deviceIconSize, root.deviceIconSize)
                fillMode: Image.PreserveAspectFit
                anchors.centerIn: parent
            }
        }

        Text {        // 名称
            text: name
            font.pixelSize: 15
            Layout.fillWidth: true
        }
        Text {        // 状态/数值
            text: value
            font.pixelSize: 15
            color: "#555"
            Layout.alignment: Qt.AlignRight
        }
    }
}
