import QtQuick
import QtQuick.Controls


ApplicationWindow {
    id: windowRoot
    width: 640
    height: 480
    minimumWidth: 640
    minimumHeight: 480
    visible: true
    title: qsTr("Hello World")

    Column {

    }

    //@WorkingGroupSet
    // Column {
    //     width: 200
    //     spacing: 10

    //     Rectangle {
    //         color: "lightblue"
    //         width: parent.width
    //         height: 50
    //         Text {
    //             text: "Header"
    //             anchors.centerIn: parent
    //         }
    //     }

    //     ListView {
    //         width: parent.width
    //         height: 300  // Set a specific height for the ListView
    //         model: ListModel {
    //             ListElement { name: "Item 1" }
    //             ListElement { name: "Item 2" }
    //             ListElement { name: "Item 3" }
    //             // More elements...
    //         }
    //         delegate: Text {
    //             text: model.name
    //         }
    //     }

    //     Rectangle {
    //         color: "lightgreen"
    //         width: parent.width
    //         height: 50
    //         Text {
    //             text: "Footer"
    //             anchors.centerIn: parent
    //         }
    //     }
    // }
}
