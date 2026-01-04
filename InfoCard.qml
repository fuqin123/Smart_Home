import QtQuick 2.0

Rectangle {
    id: root
    property alias iconSource: iconImg.source
    property string title
    property string value
    property int iconSize: 25          // 可外部覆盖
    property int cardHeight: 60
    property int cardWidth: 240
    property int iconRectSize: 40
    property int spacingAfterIcon: 10
    property int topMargin: 10
    property int titlePixelSize: 10
    property int valuePixelSize: 15
    property string iconcolor: ""
    height: cardHeight
    width: cardWidth
    color: "white"
    radius: root.radius

    Rectangle {
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.margins: root.topMargin

        /* 图标容器 */
        Rectangle {
            id: iconRect
            width: root.iconRectSize
            height: root.iconRectSize
            color: iconcolor
            radius: 5

            Image {
                id: iconImg
                sourceSize: Qt.size(root.iconSize, root.iconSize)
                fillMode: Image.PreserveAspectFit
                anchors.centerIn: parent
            }
        }

        /* 文字区域 */
        Column {
            anchors.top: iconRect.top
            anchors.left: iconRect.right
            anchors.leftMargin: root.spacingAfterIcon
            spacing: 5

            Text {                       // 标题
                text: root.title
                font.pixelSize: root.titlePixelSize
                color: "black"
            }
            Text {                       // 数值
                text: root.value
                font.pixelSize: root.valuePixelSize
                font.bold: true
            }
        }
    }
}
