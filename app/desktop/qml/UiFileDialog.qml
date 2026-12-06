import QtQuick
import QtQuick.Dialogs

// The Windows native picker supplies Explorer file operations and shortcuts.
FileDialog {
    id: root
    objectName: "filePicker:" + title
    property url initialFolder: ""
    nameFilters: [qsTrId("ui.UiFileDialog.all_files")]
    onInitialFolderChanged: {
        if (LocalFiles.information(initialFolder).directory)
            currentFolder = initialFolder;
    }
    Component.onCompleted: {
        if (LocalFiles.information(initialFolder).directory)
            currentFolder = initialFolder;
    }
}
