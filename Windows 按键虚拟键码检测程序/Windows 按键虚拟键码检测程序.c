#include<stdio.h>
#include<windows.h>
#include<stdlib.h>
#include<string.h> 

#define ARROW_UP    "↑"
#define ARROW_DOWN  "↓"
#define ARROW_LEFT  "←"
#define ARROW_RIGHT "→"

typedef struct {
    int keyCode;         
    const char* keyName;  
} KeyMapping;

KeyMapping keyMap[] = {
    // 基础控制键
    {VK_ESCAPE, "ESCAPE(ESC)"},
    {VK_SPACE, "SPACE(空格)"},
    {VK_RETURN, "RETURN(Enter)"},
    {VK_TAB, "TAB"},
    {VK_BACK, "BACK(回删)"},
    {VK_SHIFT, "SHIFT"},
    {VK_CONTROL, "CONTROL(CTRL)"},
    {VK_MENU, "MENU(Alt)"}, 
    {VK_CAPITAL, "CAPITAL(大小写锁定)"},
    {VK_UP, ARROW_UP},        
    {VK_DOWN, ARROW_DOWN},     
    {VK_LEFT, ARROW_LEFT},      
    {VK_RIGHT, ARROW_RIGHT},    
    {VK_DELETE, "DELETE(删除)"},
    {VK_INSERT, "INSERT(插入)"},
    {VK_HOME, "HOME(首页)"},
    {VK_END, "END(末尾)"},
    {VK_PRIOR, "PAGEUP(上页)"},
    {VK_NEXT, "PAGEDOWN(下页)"},
    {VK_SCROLL, "SCROLLLOCK(滚动锁定)"},
    {VK_NUMLOCK, "NUMLOCK(小键盘锁定)"},
    {VK_PAUSE, "PAUSE(暂停)"},

    // 主键盘数字键 0-9
    {0x30, "数字0"},
    {0x31, "数字1"},
    {0x32, "数字2"},
    {0x33, "数字3"},
    {0x34, "数字4"},
    {0x35, "数字5"},
    {0x36, "数字6"},
    {0x37, "数字7"},
    {0x38, "数字8"},
    {0x39, "数字9"},

    // 主键盘字母键 A-Z
    {0x41, "字母A"},
    {0x42, "字母B"},
    {0x43, "字母C"},
    {0x44, "字母D"},
    {0x45, "字母E"},
    {0x46, "字母F"},
    {0x47, "字母G"},
    {0x48, "字母H"},
    {0x49, "字母I"},
    {0x4A, "字母J"},
    {0x4B, "字母K"},
    {0x4C, "字母L"},
    {0x4D, "字母M"},
    {0x4E, "字母N"},
    {0x4F, "字母O"},
    {0x50, "字母P"},
    {0x51, "字母Q"},
    {0x52, "字母R"},
    {0x53, "字母S"},
    {0x54, "字母T"},
    {0x55, "字母U"},
    {0x56, "字母V"},
    {0x57, "字母W"},
    {0x58, "字母X"},
    {0x59, "字母Y"},
    {0x5A, "字母Z"},

    // 功能键 F1-F12
    {VK_F1, "F1"},
    {VK_F2, "F2"},
    {VK_F3, "F3"},
    {VK_F4, "F4"},
    {VK_F5, "F5"},
    {VK_F6, "F6"},
    {VK_F7, "F7"},
    {VK_F8, "F8"},
    {VK_F9, "F9"},
    {VK_F10, "F10"},
    {VK_F11, "F11"},
    {VK_F12, "F12"},

    // 小键盘（数字/功能键）
    {VK_NUMPAD0, "小键盘 0"},
    {VK_NUMPAD1, "小键盘 1"},
    {VK_NUMPAD2, "小键盘 2"},
    {VK_NUMPAD3, "小键盘 3"},
    {VK_NUMPAD4, "小键盘 4"},
    {VK_NUMPAD5, "小键盘 5"},
    {VK_NUMPAD6, "小键盘 6"},
    {VK_NUMPAD7, "小键盘 7"},
    {VK_NUMPAD8, "小键盘 8"},
    {VK_NUMPAD9, "小键盘 9"},
    {VK_DECIMAL, "小键盘 ."},
    {VK_DIVIDE, "小键盘 /"},
    {VK_MULTIPLY, "小键盘 *"},
    {VK_SUBTRACT, "小键盘 -"},
    {VK_ADD, "小键盘 +"},
    {VK_SEPARATOR, "小键盘 ,"},

    // 鼠标按键（虚拟键码）
    {VK_LBUTTON, "鼠标左键"},
    {VK_RBUTTON, "鼠标右键"},
    {VK_MBUTTON, "鼠标中键(滚轮键)"},
    {VK_XBUTTON1, "鼠标侧键1(前进)"},
    {VK_XBUTTON2, "鼠标侧键2(后退)"},

    // 主键盘特殊符号键（OEM键）
    {VK_OEM_1, " ;"},        
    {VK_OEM_PLUS, " +"},     
    {VK_OEM_COMMA, " ,"},    
    {VK_OEM_MINUS, " -"},    
    {VK_OEM_PERIOD, " ."},    
    {VK_OEM_2, " /"},         
    {VK_OEM_3, " `"},      
    {VK_OEM_4, " ["},      
    {VK_OEM_5, " \\ "},      
    {VK_OEM_6, " ]"},      
    {VK_OEM_7, " '"},       
    {VK_OEM_8, " 特殊符号"}, 
    {VK_OEM_102, " <-"},  

    // 修饰键
/*  {VK_LSHIFT, "左SHIFT"},
    {VK_RSHIFT, "右SHIFT"},
    {VK_LCONTROL, "左CTRL"},
    {VK_RCONTROL, "右CTRL"},
    {VK_LMENU, "左ALT"},
    {VK_RMENU, "右ALT"},*/
    {VK_LWIN, "左WIN键"},
    {VK_RWIN, "右WIN键"},
    {VK_APPS, "菜单键(右键菜单)"}
};

int lastPressedKey = -1;

const char* getKeyName(int keyCode) {
    int mapSize = sizeof(keyMap) / sizeof(KeyMapping);
    for (int i = 0; i < mapSize; i++) {
        if (keyMap[i].keyCode == keyCode) {
            return keyMap[i].keyName;
        }
    }
    return "未知按键";
}

int main() {
    printf("=== Windows 按键虚拟键码检测程序 ===\n");
    printf("按下任意键查看对应的虚拟键码，按 CTRL+ALT 退出程序\n\n");

    // 主循环：持续检测按键
    while (1) {
           // 同时检测CTRL+ALT是否都被按下
           if ((GetAsyncKeyState(VK_CONTROL) & 0x8000) && (GetAsyncKeyState(VK_MENU) & 0x8000)) {
               printf("\n检测到 CTRL+ALT 组合键，程序已退出！\n");
               return 0;
           }
   
           int currentPressedKey = -1;
            // 遍历常用按键范围（0-255 覆盖大部分虚拟键码）
           for (int key = 0; key <= 0xFF; key++) {
            // GetAsyncKeyState 返回值的最高位表示按键是否被按下
               if (GetAsyncKeyState(key) & 0x8000) {
                   currentPressedKey = key;
                   break;
               }
           }
   
            // 仅当按键变化且有按键按下时输出
           if (currentPressedKey != -1 && currentPressedKey != lastPressedKey) {
               printf("按下的按键: %s (虚拟键码: 0x%02X)\n", getKeyName(currentPressedKey), currentPressedKey);
               lastPressedKey = currentPressedKey;
           }
            // 无按键时重置记录，避免卡键
           else if (currentPressedKey == -1) {
               lastPressedKey = -1;
           }
   
            // 降低CPU占用率，同时保证检测响应速度
           Sleep(50);
       }
   
       return 0;
   }
