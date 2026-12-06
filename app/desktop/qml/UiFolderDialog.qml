import QtQuick
import QtQuick.Dialogs

// The Windows native picker supplies Explorer file operations and shortcuts.
FolderDialog {
    id: root
    objectName: "filePicker:" + title
    property url initialFolder: ""
    onInitialFolderChanged: {
        if (LocalFiles.information(initialFolder).directory)
            currentFolder = initialFolder;
    }
    Component.onCompleted: {
        if (LocalFiles.information(initialFolder).directory)
            currentFolder = initialFolder;
    }
}
