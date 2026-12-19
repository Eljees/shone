# shone

A free, open source, minimalist shell with piping and built in commands (alongside customized ones!) with arrow navigation.

Built ENTIRELY in C on Arch Linux. Not yet tested for Windows. 

An output:
<img width="1065" height="331" alt="image" src="https://github.com/user-attachments/assets/05267a98-1686-42b6-8ec7-3c467ab1e839" />

## Available features:

**sayhi**: Prints out "hii"

**cd [dir]**: Changes directories

**plsmake [file1] [file2] ... [fileN] with [predef_flag] as [nameOfBin]**: Creates a small quick Makefile in about 15 seconds. Provided you do not add the extra keywords, plsmake is file. with and as have default text.

You can also use: **plsmake [file1] [file2] ... [fileN] as [nameofBin] with [predef_flag]** if you like this order

Tip: run **plsmake [file1] [file2] ... [fileN] as [nameofBin] with [predef_flag]** && **make** so that you get an instant binary done for you

**exit**: exits the program

All other commands are completely managed by the Unix system it is built on. (Here, Arch).





