# antistutter

antistutter is a low-level utility designed to intercept and filter wrongly repeated keyboard presses (chatter) caused by faulty mechanical keyboard switches using the native Windows API. it ensures that only intended keystrokes are registered, providing a smoother and more reliable typing experience.

---

## features

*   **windows native:** uses Win32 APIs for fast and direct input interception.
*   **chatter elimination:** filters out rapid, accidental key repeats caused by wore down mechanical keyboard switch bounce.
*   **customizable debounce time:** configurable debounce time (default set to 45ms) determines how long the system waits between signals before accepting a key press as valid.

### prerequisites

*   windows
*   though a binary is accessible in the **releases page**, if you want to configure a custom debounce time a C compiler (MinGW, MSVC) is needed to compile the source code.

### building from source

since this project is written in C and uses Windows APIs, you will need a compiler setup that supports these headers.

```bash
# example compilation command for MinGW/gcc:
gcc AntiStutter.c -o antistutter.exe -luser32 -lgdi32 -loleapi
