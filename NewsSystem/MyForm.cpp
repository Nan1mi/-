#include "MyForm.h" // Підключаємо файл, де лежить наш клас

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args) {
    Application::EnableVisualStyles();
    Application::SetCompatibleTextRenderingDefault(false);

    // ЗАПУСКАЄМО MainForm (а не MyForm!) з простору імен NewsSystem
    NewsSystem::MainForm^ form = gcnew NewsSystem::MainForm();
    Application::Run(form);

    return 0;
}