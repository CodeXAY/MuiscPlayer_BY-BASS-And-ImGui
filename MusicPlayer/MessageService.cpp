#include "MessageService.h"

void MessageSerivce::ErrorMessageBox1(LPCWSTR title, LPCWSTR text)
{
    MessageBoxEx(
        NULL,
        text,
        title,
        MB_OK,
        LANG_CHINESE_SIMPLIFIED // ”Ô—‘ ID£®”¢”Ô£©
    );
}
