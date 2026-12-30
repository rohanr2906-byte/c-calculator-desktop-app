
#include <windows.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

// Global variables
HWND display;
HWND expressionDisplay;

double firstNumber = 0;
char operation = '\0';
int newNumber = 1;

// GUI resources
HBRUSH backgroundBrush;
HBRUSH displayBrush;
HFONT displayFont;
HFONT expressionFont;
HFONT buttonFont;

// Calculator buttons
const char *buttons[] = {
    "C", "Back", "/", "*",
    "7", "8", "9", "-",
    "4", "5", "6", "+",
    "1", "2", "3", "=",
    "0", "."
};

// Perform arithmetic operations
int calculate(double a, double b, char op, double *result)
{
    switch (op)
    {
        case '+':
            *result = a + b;
            break;

        case '-':
            *result = a - b;
            break;

        case '*':
            *result = a * b;
            break;

        case '/':
            if (b == 0)
                return 0;

            *result = a / b;
            break;

        default:
            return 0;
    }

    return isfinite(*result);
}

// Display error messages
void showError(const char *message)
{
    SetWindowTextA(display, message);
    operation = '\0';
    newNumber = 1;
}

// Update the upper calculation display
void updateExpression(const char *current, int completed)
{
    char expression[128];

    if (operation != '\0')
    {
        if (current == NULL)
        {
            snprintf(expression, sizeof(expression),
                     "%.12g %c",
                     firstNumber, operation);
        }
        else
        {
            snprintf(expression, sizeof(expression),
                     "%.12g %c %s%s",
                     firstNumber, operation, current,
                     completed ? " =" : "");
        }
    }
    else
    {
        strcpy(expression, "");
    }

    SetWindowTextA(expressionDisplay, expression);
}

// Handle calculator buttons
void handleButton(int id)
{
    char text[64];
    char output[64];

    const char *key = buttons[id - 100];

    GetWindowTextA(display, text, sizeof(text));

    // Clear button
    if (strcmp(key, "C") == 0)
    {
        SetWindowTextA(display, "0");
        SetWindowTextA(expressionDisplay, "");

        firstNumber = 0;
        operation = '\0';
        newNumber = 1;

        return;
    }

    // Backspace button
    if (strcmp(key, "Back") == 0)
    {
        if (!newNumber)
        {
            int length = strlen(text);

            if (length > 1)
                text[length - 1] = '\0';
            else
                strcpy(text, "0");

            SetWindowTextA(display, text);
            updateExpression(text, 0);
        }

        return;
    }

    // Number and decimal buttons
    if ((key[0] >= '0' && key[0] <= '9') ||
        key[0] == '.')
    {
        if (newNumber)
        {
            strcpy(text, "0");
            newNumber = 0;
        }

        // Prevent multiple decimal points
        if (key[0] == '.' &&
            strchr(text, '.') != NULL)
        {
            return;
        }

        if (strcmp(text, "0") == 0 && key[0] != '.')
        {
            strcpy(text, key);
        }
        else if (strlen(text) < 15)
        {
            strcat(text, key);
        }

        SetWindowTextA(display, text);
        updateExpression(text, 0);

        return;
    }

    // Ignore operations while an error is displayed
    if (strncmp(text, "Error", 5) == 0)
        return;

    // Equal button
    if (strcmp(key, "=") == 0)
    {
        if (operation != '\0' && !newNumber)
        {
            double secondNumber = atof(text);
            double result;

            // Show complete calculation
            updateExpression(text, 1);

            if (!calculate(firstNumber, secondNumber,
                           operation, &result))
            {
                if (operation == '/' && secondNumber == 0)
                    showError("Error: Division by zero");
                else
                    showError("Error: Invalid result");

                return;
            }

            snprintf(output, sizeof(output),
                     "%.12g", result);

            SetWindowTextA(display, output);

            operation = '\0';
            newNumber = 1;
        }

        return;
    }

    // Arithmetic operator buttons
    if (strchr("+-*/", key[0]) != NULL)
    {
        double currentNumber = atof(text);

        // Consecutive calculations
        if (operation != '\0' && !newNumber)
        {
            double result;

            if (!calculate(firstNumber, currentNumber,
                           operation, &result))
            {
                showError("Error: Invalid calculation");
                return;
            }

            currentNumber = result;

            snprintf(output, sizeof(output),
                     "%.12g", result);

            SetWindowTextA(display, output);
        }

        firstNumber = currentNumber;
        operation = key[0];
        newNumber = 1;

        // Show first number and operator
        updateExpression(NULL, 0);
    }
}

// Handle Windows events
LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg,
                            WPARAM wParam, LPARAM lParam)
{
    switch (msg)
    {
        case WM_CREATE:
        {
            displayBrush = CreateSolidBrush(
                RGB(11, 20, 31)
            );

            // Main result font
            displayFont = CreateFontA(
                -26, 0, 0, 0, FW_BOLD,
                FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, 0, 0,
                CLEARTYPE_QUALITY, 0, "Segoe UI"
            );

            // Upper expression font
            expressionFont = CreateFontA(
                -16, 0, 0, 0, FW_NORMAL,
                FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, 0, 0,
                CLEARTYPE_QUALITY, 0, "Segoe UI"
            );

            // Button font
            buttonFont = CreateFontA(
                -20, 0, 0, 0, FW_SEMIBOLD,
                FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, 0, 0,
                CLEARTYPE_QUALITY, 0, "Segoe UI"
            );

            // Upper calculation display
            expressionDisplay = CreateWindowA(
                "STATIC", "",
                WS_CHILD | WS_VISIBLE |
                SS_RIGHT | SS_CENTERIMAGE,
                16, 16, 312, 25,
                hwnd, NULL, NULL, NULL
            );

            SendMessage(
                expressionDisplay,
                WM_SETFONT,
                (WPARAM)expressionFont,
                TRUE
            );

            // Lower result display
            display = CreateWindowA(
                "STATIC", "0",
                WS_CHILD | WS_VISIBLE |
                SS_RIGHT | SS_CENTERIMAGE,
                16, 41, 312, 35,
                hwnd, NULL, NULL, NULL
            );

            SendMessage(
                display,
                WM_SETFONT,
                (WPARAM)displayFont,
                TRUE
            );

            // Create calculator buttons
            for (int i = 0; i < 18; i++)
            {
                int row = i / 4;
                int col = i % 4;

                int x = 16 + col * 80;
                int y = 94 + row * 58;
                int width = 72;

                // Wider zero button
                if (i == 16)
                {
                    x = 16;
                    width = 152;
                }

                // Wider decimal button
                if (i == 17)
                {
                    x = 176;
                    width = 152;
                }

                HWND button = CreateWindowA(
                    "BUTTON",
                    buttons[i],
                    WS_CHILD | WS_VISIBLE |
                    BS_OWNERDRAW | WS_TABSTOP,
                    x, y, width, 48,
                    hwnd,
                    (HMENU)(INT_PTR)(100 + i),
                    NULL, NULL
                );

                SendMessage(
                    button,
                    WM_SETFONT,
                    (WPARAM)buttonFont,
                    TRUE
                );
            }

            return 0;
        }

        // Display colours
        case WM_CTLCOLORSTATIC:
        {
            if ((HWND)lParam == display ||
                (HWND)lParam == expressionDisplay)
            {
                HDC hdc = (HDC)wParam;

                if ((HWND)lParam == expressionDisplay)
                    SetTextColor(hdc, RGB(170, 187, 203));
                else
                    SetTextColor(hdc, RGB(230, 245, 245));

                SetBkColor(hdc, RGB(11, 20, 31));

                return (LRESULT)displayBrush;
            }

            break;
        }

        // Custom button appearance
        case WM_DRAWITEM:
        {
            DRAWITEMSTRUCT *item =
                (DRAWITEMSTRUCT *)lParam;

            if (item->CtlType != ODT_BUTTON)
                break;

            int id = item->CtlID;

            if (id < 100 || id > 117)
                break;

            COLORREF colour = RGB(40, 55, 71);

            // Clear button
            if (id == 100)
                colour = RGB(115, 59, 67);

            // Arithmetic operators
            else if (id == 102 || id == 103 ||
                     id == 107 || id == 111)
                colour = RGB(54, 83, 106);

            // Equal button
            else if (id == 115)
                colour = RGB(8, 126, 139);

            // Button pressed
            if (item->itemState & ODS_SELECTED)
                colour = RGB(75, 100, 120);

            HBRUSH brush = CreateSolidBrush(colour);

            FillRect(item->hDC, &item->rcItem, brush);
            DeleteObject(brush);

            SetBkMode(item->hDC, TRANSPARENT);
            SetTextColor(
                item->hDC, RGB(255, 255, 255)
            );

            HFONT oldFont = (HFONT)SelectObject(
                item->hDC, buttonFont
            );

            RECT rect = item->rcItem;

            DrawTextA(
                item->hDC,
                buttons[id - 100],
                -1,
                &rect,
                DT_CENTER |
                DT_VCENTER |
                DT_SINGLELINE
            );

            SelectObject(item->hDC, oldFont);

            if (item->itemState & ODS_FOCUS)
                DrawFocusRect(item->hDC, &rect);

            return TRUE;
        }

        // Handle button clicks
        case WM_COMMAND:

            if (HIWORD(wParam) == BN_CLICKED &&
                LOWORD(wParam) >= 100 &&
                LOWORD(wParam) <= 117)
            {
                handleButton(LOWORD(wParam));
            }

            return 0;

        // Close application
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;
    }

    return DefWindowProcA(
        hwnd, msg, wParam, lParam
    );
}

// Main entry point
int WINAPI WinMain(HINSTANCE hInstance,
                   HINSTANCE hPrevInstance,
                   LPSTR lpCmdLine,
                   int nCmdShow)
{
    backgroundBrush = CreateSolidBrush(
        RGB(23, 33, 46)
    );

    WNDCLASSA wc = {0};

    wc.lpfnWndProc = WindowProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = "CalculatorWindow";
    wc.hbrBackground = backgroundBrush;
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    if (!RegisterClassA(&wc))
    {
        DeleteObject(backgroundBrush);
        return 1;
    }

    DWORD style = WS_OVERLAPPED |
                  WS_CAPTION |
                  WS_SYSMENU |
                  WS_MINIMIZEBOX;

    RECT size = {0, 0, 344, 394};

    AdjustWindowRect(&size, style, FALSE);

    HWND hwnd = CreateWindowA(
        "CalculatorWindow",
        "Simple Calculator",
        style,
        CW_USEDEFAULT,
        CW_USEDEFAULT,
        size.right - size.left,
        size.bottom - size.top,
        NULL, NULL,
        hInstance, NULL
    );

    if (hwnd == NULL)
        return 1;

    ShowWindow(hwnd, nCmdShow);

    MSG msg;

    while (GetMessage(&msg, NULL, 0, 0) > 0)
    {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    // Release graphical resources
    DeleteObject(displayFont);
    DeleteObject(expressionFont);
    DeleteObject(buttonFont);
    DeleteObject(displayBrush);
    DeleteObject(backgroundBrush);

    return 0;
}
