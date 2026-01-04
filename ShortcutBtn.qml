import QtQuick 2.0
import QtQuick.Controls 2.0

Button{
    width: 240; height: 50
    property string name: ""
    background: Rectangle {
        color: "#DEECFC"
        radius: 8
        Text {
            text: name
            color: "#3B82F6"
            anchors.centerIn: parent
        }
    }
}

