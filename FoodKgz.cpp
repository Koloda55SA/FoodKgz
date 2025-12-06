// ========================================
// FOOD KGZ - СИСТЕМА РЕСТОРАННОГО РАСЧЕТА
// ========================================
// C++/CLI Windows Forms Application
// Ресторан "Food Kgz"
// ========================================

#include "FoodKgzForm.h"

using namespace System;
using namespace System::Windows::Forms;

[STAThreadAttribute]
int main(array<String^>^ args) {
	Application::EnableVisualStyles();
	Application::SetCompatibleTextRenderingDefault(false);
	FoodKgz::FoodKgzForm^ form = gcnew FoodKgz::FoodKgzForm();
	Application::Run(form);
	return 0;
}

