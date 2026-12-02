@'
# HELP - Simple Line Editor

## Available Commands

1. Insert Line - Adds text at the specified line number.
2. Delete Line - Deletes the selected line.
3. Display Document - Displays all lines with line numbers.
4. Save File - Saves the document into document.txt.
5. Load File - Loads the saved document.
6. Search Word - Searches for a word and displays matching line numbers.
7. Exit - Closes the editor.

## Example

Choose 1 to insert a line.

Enter line number: 1

Enter text: Hello World

Choose 3 to display the document.

Output:
1. Hello World
'@ | Set-Content HELP.md