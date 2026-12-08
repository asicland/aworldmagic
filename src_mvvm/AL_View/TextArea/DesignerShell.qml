import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: root
    
    property alias outputText: textArea.text
    property string prompt: "[Designer Shell]$ "
    
    signal commandEntered(string command)
    
    property int inputStartPosition: 0
    property var commandHistory: []
    property int historyIndex: -1
    property string currentInputBeforeHistory: ""
    
    // Following Qt Text Editor example pattern with Flickable
    Flickable {
        id: flickable
        flickableDirection: Flickable.VerticalFlick
        anchors.fill: parent
        anchors.margins: 2
        
        ScrollBar.vertical: ScrollBar {
            policy: ScrollBar.AsNeeded
        }
        
        // TextArea.flickable pattern from Qt Text Editor example
        TextArea.flickable: TextArea {
            id: textArea
            textFormat: Qt.RichText
            wrapMode: TextArea.Wrap
            focus: true
            selectByMouse: true
            persistentSelection: true
            
            font.family: "Consolas, 'Courier New', monospace"
            font.pixelSize: 12
            
            background: Rectangle {
                color: "#1e1e1e"
                border.color: "#3a3a3a"
                border.width: 1
                radius: 4
            }
            
            color: "#d4d4d4"
            
            text: "AWorldMagic Designer Shell v1.0<br>" +
                  "Copyright (c) Asicland. All rights reserved.<br>" +
                  "<br>" +
                  "Welcome! Type 'help' or '?' for available commands.<br>" +
                  "----------------------------------------<br>" + prompt
            
            // Track input start position (after last prompt)
            Component.onCompleted: {
                // Use textArea.length instead of text.length to get plain text position
                inputStartPosition = textArea.length
            }
            
            // Handle Enter key to execute command
            Keys.onPressed: function(event) {
                if (event.key === Qt.Key_Return || event.key === Qt.Key_Enter) {
                    // Prevent default newline behavior
                    event.accepted = true
                    
                    // Get the full command text after the last prompt
                    // Find the last occurrence of the prompt in the HTML text
                    var currentText = textArea.text
                    var lastPromptIndex = currentText.lastIndexOf(prompt)
                    var fullCommandText
                    var trimmedCommand
                    
                    

                    if (lastPromptIndex === -1) {
                        // Prompt not found, use inputStartPosition as fallback
                        fullCommandText = currentText.substring(inputStartPosition)
                        console.log("1. [HDEBUG] fullCommandText= ", fullCommandText)
                        trimmedCommand = stripHtmlTags(fullCommandText)
                    } else {
                        // Extract text after the last prompt
                        fullCommandText = currentText.substring(lastPromptIndex + prompt.length)
                        console.log("2. [HDEBUG] fullCommandText= ", fullCommandText)
                        // Strip HTML tags to get plain text command using helper function
                        trimmedCommand = stripHtmlTags(fullCommandText)
                    }
                    console.log("3. [HDEBUG] trimmedCommand= ", trimmedCommand)
                    
                    // Only execute if command is not empty (check both string and length)
                    if (trimmedCommand !== "" && trimmedCommand.length > 0) {
                        // Execute command and send signal with full command text
                        executeCommand(trimmedCommand)
                    } else {
                        // If empty command, do NOT send signal - just add new prompt
                        // Replace current empty input with newline and prompt
                        appendPrompt()
                    }
                } else if (event.key === Qt.Key_Backspace) {
                    // Prevent deleting the prompt
                    if (cursorPosition <= inputStartPosition) {
                        event.accepted = true
                    }
                } else if (event.key === Qt.Key_Up) {
                    // Navigate to previous command in history
                    event.accepted = true
                    navigateHistoryUp()
                } else if (event.key === Qt.Key_Down) {
                    // Navigate to next command in history
                    event.accepted = true
                    navigateHistoryDown()
                } else if ((event.key === Qt.Key_V && (event.modifiers & Qt.ControlModifier))
                        || (event.key === Qt.Key_Insert && (event.modifiers & Qt.ShiftModifier))) {
                    // Block default TextArea paste so history/prompt HTML is not overwritten.
                    event.accepted = true
                    pasteClipboardIntoInput()
                }
            }
            
            // Update input start position when text changes (but not from user input)
            onTextChanged: {
                // Auto-scroll to keep cursor visible
                flickable.contentY = Math.max(0, textArea.cursorRectangle.y + textArea.cursorRectangle.height - flickable.height)
            }
            
            // Context menu for right-click - INSIDE TextArea
            Menu {
                id: contextMenu

                onAboutToShow: {
                    pasteMenuItem.enabled = clipboardHasPasteText()
                }
                
                MenuItem {
                    text: "Copy Selection"
                    enabled: textArea.selectedText.length > 0
                    onTriggered: {
                        if (textArea.selectedText.length > 0) {
                            // Copy selected text to clipboard (strip HTML tags for plain text)
                            var plainText = stripHtmlTags(textArea.selectedText)
                            ClipboardHelper.setText(plainText);
                            appendText("Success: Selection copied to clipboard", "#FFD700")
                        }
                    }
                }
                
                MenuItem {
                    text: "Copy All"
                    onTriggered: {
                        // Copy all text to clipboard (strip HTML tags for plain text)
                        var plainText = stripHtmlTags(textArea.text)
                        ClipboardHelper.setText(plainText);
                        // Display success message in yellow
                        appendText("Success: All text copied to clipboard", "#FFD700")
                    }
                }

                MenuItem {
                    id: pasteMenuItem
                    text: "Paste"
                    enabled: false
                    onTriggered: {
                        pasteClipboardIntoInput()
                    }
                }
                
                MenuItem {
                    text: "Clear Screen"
                    onTriggered: {
                        clearScreen()
                    }
                }
            }
            
            // TapHandler for right-click context menu - INSIDE TextArea
            TapHandler {
                acceptedButtons: Qt.RightButton
                onTapped: function(eventPoint) {
                    contextMenu.popup()
                }
            }
        }
    }
    
    // Helper function to strip HTML tags and entities more robustly
    function stripHtmlTags(htmlText) {
        if (!htmlText) return ""
        var text = htmlText
        
        // First, remove <style> blocks completely (including CSS content between tags)
        text = text.replace(/<style[^>]*>[\s\S]*?<\/style>/gi, "")
        
        // Convert <br> tags to newlines before removing other tags
        text = text.replace(/<br\s*\/?>/gi, "\n")
        
        // Remove all HTML tags (including closing tags like </p>, </body>, </html>)
        // This regex matches < followed by optional /, then any characters except >, then >
        text = text.replace(/<\/?[^>]*>/g, "")
        
        // Decode HTML entities (do this after removing tags to avoid conflicts)
        text = text.replace(/&nbsp;/g, " ")
        text = text.replace(/&amp;/g, "&")
        text = text.replace(/&lt;/g, "<")
        text = text.replace(/&gt;/g, ">")
        text = text.replace(/&quot;/g, '"')
        text = text.replace(/&#39;/g, "'")
        text = text.replace(/&#x27;/g, "'")
        text = text.replace(/&#x2F;/g, "/")
        text = text.replace(/&#10;/g, "\n")
        text = text.replace(/&#13;/g, "\r")
        
        // Remove any remaining stray HTML-like characters that might have been missed
        text = text.replace(/[<>]/g, "")
        
        // Clean up multiple consecutive newlines (more than 2) to max 2
        text = text.replace(/\n{3,}/g, "\n\n")
        
        return text.trim()
    }

    function flattenClipboardNewlines(text) {
        if (!text) return ""
        return text.replace(/\r\n/g, " ").replace(/\n/g, " ").replace(/\r/g, " ")
    }

    function clipboardHasPasteText() {
        if (typeof ClipboardHelper === "undefined") return false
        var plain = flattenClipboardNewlines(stripHtmlTags(ClipboardHelper.getText()))
        return plain.length > 0
    }

    function currentInputText() {
        var currentText = textArea.text
        var lastPromptIndex = currentText.lastIndexOf(prompt)

        if (lastPromptIndex !== -1) {
            var textAfterPrompt = currentText.substring(lastPromptIndex + prompt.length)
            var inputEndIndex = textAfterPrompt.indexOf("<br>")
            if (inputEndIndex !== -1) {
                return stripHtmlTags(textAfterPrompt.substring(0, inputEndIndex))
            }
            return stripHtmlTags(textAfterPrompt)
        }

        var fullCommandText = currentText.substring(inputStartPosition)
        var fallbackEndIndex = fullCommandText.indexOf("<br>")
        if (fallbackEndIndex !== -1) {
            return stripHtmlTags(fullCommandText.substring(0, fallbackEndIndex))
        }
        return stripHtmlTags(fullCommandText)
    }

    function pasteClipboardIntoInput() {
        if (typeof ClipboardHelper === "undefined") return
        var plain = flattenClipboardNewlines(stripHtmlTags(ClipboardHelper.getText()))
        if (!plain || plain.length === 0) return
        replaceCurrentInput(currentInputText() + plain)
    }
    
    function executeCommand(command) {
        // Double check: do NOT send signal if command is empty or whitespace only
        if (!command || command === "" || command.trim() === "" || command.length === 0) {
            return
        }
        
        // Handle 'cls' command locally - don't send signal
        if (command.trim().toLowerCase() === "cls") {
            // Add to history
            addToHistory(command)
            // Reset history navigation
            historyIndex = -1
            currentInputBeforeHistory = ""
            // Clear screen and show welcome message
            clearScreen()
            return
        }
        
        // Add command to history (maximum 30 commands)
        addToHistory(command)
        
        // Reset history navigation
        historyIndex = -1
        currentInputBeforeHistory = ""
        
        // Add newline after command so it appears on its own line
        //textArea.text += "<br>"
        
        // Emit signal with full command text
        root.commandEntered(command)
        
        // Note: appendPrompt() will be called by appendResponse/appendError after the response is received
    }
    
    function addToHistory(command) {
        // Don't add if it's the same as the last command
        if (commandHistory.length > 0 && commandHistory[commandHistory.length - 1] === command) {
            return
        }
        
        // Add to history
        commandHistory.push(command)
        
        // Limit to maximum 30 commands
        if (commandHistory.length > 30) {
            commandHistory.shift() // Remove oldest command
        }
    }
    
    function navigateHistoryUp() {
        if (commandHistory.length === 0) return
        
        // Save current input if starting to browse history
        if (historyIndex === -1) {
            currentInputBeforeHistory = currentInputText()
            historyIndex = commandHistory.length - 1
        } else {
            // Move to previous command
            if (historyIndex > 0) {
                historyIndex--
            }
        }
        
        // Replace current input with history command
        replaceCurrentInput(commandHistory[historyIndex])
    }
    
    function navigateHistoryDown() {
        if (commandHistory.length === 0) return
    
        // If not browsing history (historyIndex === -1), do nothing
        if (historyIndex === -1) return
    
        // Move to next command
        if (historyIndex < commandHistory.length - 1) {
            historyIndex++
            replaceCurrentInput(commandHistory[historyIndex])
        } else {
            // At the end, restore original input
            // Only restore if we have a saved input
            if (currentInputBeforeHistory !== undefined && currentInputBeforeHistory !== null) {
                replaceCurrentInput(currentInputBeforeHistory)
            }
            historyIndex = -1
            currentInputBeforeHistory = ""
        }
    }
    
    function replaceCurrentInput(newText) {
        // Find the last occurrence of the prompt in the HTML text
        var currentText = textArea.text
        var lastPromptIndex = currentText.lastIndexOf(prompt)
    
        if (lastPromptIndex === -1) {
            // Prompt not found, use inputStartPosition as fallback
            var textBeforeInput = textArea.text.substring(0, inputStartPosition)
            textArea.text = textBeforeInput + newText
        } else {
            // Find where the current input ends - look for the first <br> or response marker after the prompt
            var textAfterPrompt = currentText.substring(lastPromptIndex + prompt.length)
            
            // Find the end of the current input (before any responses)
            // Look for patterns that indicate a response started (like "[ SYSTEM ]", "[ ERROR ]", or just a <br> followed by content)
            var inputEndIndex = textAfterPrompt.indexOf("<br>")
            
            if (inputEndIndex === -1) {
                // No <br> found, replace everything after prompt
                var textBeforeInput = currentText.substring(0, lastPromptIndex + prompt.length)
                textArea.text = textBeforeInput + newText
            } else {
                // Replace only up to the first <br> (the input area), preserve responses/errors after it
                var textBeforeInput = currentText.substring(0, lastPromptIndex + prompt.length)
                var textAfterInput = currentText.substring(lastPromptIndex + prompt.length + inputEndIndex)
                textArea.text = textBeforeInput + newText + textAfterInput
            }
        }
    
        // Update inputStartPosition and cursor position AFTER text is set
        // Find the last prompt in the NEW text and calculate position after it
        var updatedText = textArea.text
        var newLastPromptIndex = updatedText.lastIndexOf(prompt)
        
        if (newLastPromptIndex !== -1) {
            // Get the plain text up to and including the prompt
            var textUpToPrompt = updatedText.substring(0, newLastPromptIndex + prompt.length)
            // Calculate plain text length using stripHtmlTags (since we're using RichText)
            inputStartPosition = stripHtmlTags(textUpToPrompt).length
        }
        
        textArea.cursorPosition = textArea.length
    }
    
    function appendPrompt() {
        textArea.text += prompt
        // Use textArea.length instead of text.length to get plain text position
        inputStartPosition = textArea.length
        textArea.cursorPosition = textArea.length
    }
    
    function appendText(text, color) {
        // Use provided color or default to #d4d4d4 if not specified
        var textColor = color || "#d4d4d4"
        
        // Convert newlines to HTML line breaks first
        var textWithBreaks = text.replace(/\n/g, "<br>")
        // Escape HTML special characters
        var escapedText = textWithBreaks.replace(/&/g, "&amp;").replace(/</g, "&lt;").replace(/>/g, "&gt;")
        // Re-insert <br> tags after escaping (they were escaped as &lt;br&gt;)
        escapedText = escapedText.replace(/&lt;br&gt;/g, "<br>")
        // Wrap in span with specified color
        var coloredText = '<span style="color: ' + textColor + ';">' + escapedText + '</span>'
        textArea.text += coloredText + "<br>"
        // Use textArea.length for plain text position
        inputStartPosition = textArea.length
        textArea.cursorPosition = textArea.length
        // Add new prompt after response
        appendPrompt()
    }
    

    function appendResponse(text) {
        // Use appendText with light green color for responses (#90EE90)
        appendText(text, "#90EE90")
    }
    
    function appendError(text) {
        // Use appendText with red color (#ff4444)
        appendText(text, "#ff4444")
    }
    
    /*
    function appendOutput(text) {
        // Insert output before the current input line
        
        var currentInput = textArea.text.substring(inputStartPosition)
        textArea.text = textArea.text.substring(0, inputStartPosition) + text + "\n" + currentInput
        inputStartPosition = textArea.text.length - currentInput.length
        textArea.cursorPosition = textArea.text.length
    }
    
    function appendError(text) {
        var errorText = "[ERROR] " + text
        appendOutput(errorText)
    }
    
    function appendSuccess(text) {
        var successText = "[SUCCESS] " + text
        appendOutput(successText)
    }
    */
    
    function clear() {
        textArea.text = prompt
        // Use textArea.length for plain text position
        inputStartPosition = textArea.length
        textArea.cursorPosition = textArea.length
    }
    
    function clearScreen() {
        // Clear all screen content and display welcome message with prompt
        var welcomeMessage = "AWorldMagic Designer Shell v1.0<br>" +
                            "Copyright (c) Asicland. All rights reserved.<br>" +
                            "<br>" +
                            "Welcome! Type 'help' or '?' for available commands.<br>" +
                            "----------------------------------------<br>" + prompt
        textArea.text = welcomeMessage
        // Use textArea.length for plain text position
        inputStartPosition = textArea.length
        textArea.cursorPosition = textArea.length
    }
}
