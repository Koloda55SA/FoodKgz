#include "FoodKgzForm.h"

using namespace System::IO;
using namespace System::Text;

namespace FoodKgz {

	// Реализация методов вынесена сюда, чтобы разгрузить заголовочный файл
	// Это помогает конструктору форм "видеть" только структуру класса

	void FoodKgzForm::InitializeCustomData() {
		// Переменные уже инициализированы в конструкторе
		
		// Попытка загрузить меню из БД (если подключено)
		if (dbManager != nullptr && dbManager->IsConnected()) {
			List<FoodKgzData::MenuItem^>^ dbMenu = dbManager->LoadMenuFromDatabase();
			if (dbMenu != nullptr && dbMenu->Count > 0) {
				menuItems = dbMenu;
				UpdateMenuDisplay();
				statusLabel->Text = L"Меню загружено из базы данных";
				return;
			}
		}
		
		// Если БД не подключена или меню пустое - загружаем из кода
		// Добавляем только элементы меню

		// Супы
		AddMenuItem(1, L"Шорпо", L"Супы", 250.0, L"Традиционный кыргызский суп с мясом");
		AddMenuItem(2, L"Лагман", L"Супы", 280.0, L"Лапша с овощами и мясом");
		AddMenuItem(3, L"Борщ", L"Супы", 300.0, L"Классический борщ со сметаной");

		// Основные блюда
		AddMenuItem(4, L"Плов", L"Основные блюда", 350.0, L"Узбекский плов с бараниной");
		AddMenuItem(5, L"Бешбармак", L"Основные блюда", 450.0, L"Национальное блюдо с кониной");
		AddMenuItem(6, L"Шашлык", L"Основные блюда", 400.0, L"Шашлык из баранины (5 шт)");
		AddMenuItem(7, L"Манты", L"Основные блюда", 320.0, L"Манты с мясом (8 шт)");
		AddMenuItem(8, L"Куурдак", L"Основные блюда", 380.0, L"Жареное мясо с картофелем");

		// Салаты
		AddMenuItem(9, L"Оливье", L"Салаты", 200.0, L"Классический салат оливье");
		AddMenuItem(10, L"Салат Цезарь", L"Салаты", 280.0, L"Салат цезарь с курицей");
		AddMenuItem(11, L"Салат из свежих овощей", L"Салаты", 180.0, L"Свежие овощи с заправкой");

		// Напитки
		AddMenuItem(12, L"Чай", L"Напитки", 50.0, L"Черный или зеленый чай");
		AddMenuItem(13, L"Кофе", L"Напитки", 120.0, L"Американо или капучино");
		AddMenuItem(14, L"Компот", L"Напитки", 80.0, L"Домашний компот из фруктов");
		AddMenuItem(15, L"Айран", L"Напитки", 100.0, L"Традиционный кисломолочный напиток");

		// Десерты
		AddMenuItem(16, L"Баклава", L"Десерты", 150.0, L"Восточная сладость");
		AddMenuItem(17, L"Медовник", L"Десерты", 200.0, L"Торт медовик");
		AddMenuItem(18, L"Мороженое", L"Десерты", 120.0, L"Пломбир или эскимо");

		UpdateMenuDisplay();
		UpdateOrderDisplay();
	}

	void FoodKgzForm::AddMenuItem(System::Int32 id, String^ name, String^ category, System::Double price, String^ description) {
		FoodKgzData::MenuItem^ item = gcnew FoodKgzData::MenuItem();
		item->id = id;
		item->name = name;
		item->category = category;
		item->price = price;
		item->description = description;
		menuItems->Add(item);
	}

	void FoodKgzForm::UpdateMenuDisplay() {
		categoryComboBox->Items->Clear();
		categoryComboBox->Items->Add(L"Все категории");
		categoryComboBox->Items->Add(L"Супы");
		categoryComboBox->Items->Add(L"Основные блюда");
		categoryComboBox->Items->Add(L"Салаты");
		categoryComboBox->Items->Add(L"Напитки");
		categoryComboBox->Items->Add(L"Десерты");
		categoryComboBox->SelectedIndex = 0;

		FilterMenuByCategory();
	}

	void FoodKgzForm::FilterMenuByCategory() {
		menuListBox->Items->Clear();
		if (categoryComboBox->SelectedItem == nullptr) return;

		String^ selectedCategory = categoryComboBox->SelectedItem->ToString();

		for each (FoodKgzData::MenuItem ^ item in menuItems) {
			if (selectedCategory == L"Все категории") {
				String^ displayText = item->name + L" - " + item->price.ToString() + L" сом";
				menuListBox->Items->Add(displayText);
			}
			else if (item->category == selectedCategory) {
				String^ displayText = item->name + L" - " + item->price.ToString() + L" сом";
				menuListBox->Items->Add(displayText);
			}
		}
	}

	void FoodKgzForm::UpdateOrderDisplay() {
		orderListBox->Items->Clear();
		totalAmount = System::Double(0.0);

		for each (FoodKgzData::OrderItem ^ item in currentOrder) {
			String^ displayText = item->name + L" x" + item->quantity.ToString() + L" = " + item->total.ToString() + L" сом";
			orderListBox->Items->Add(displayText);
			totalAmount += item->total;
		}

		totalLabel->Text = L"💰 ИТОГО: " + totalAmount.ToString() + L" сом";
		statusLabel->Text = L"Позиций в заказе: " + currentOrder->Count.ToString() + L" | Сумма: " + totalAmount.ToString() + L" сом";
	}

	FoodKgzData::MenuItem^ FoodKgzForm::GetSelectedMenuItem() {
		if (menuListBox->SelectedIndex == -1) return nullptr;
		if (categoryComboBox->SelectedItem == nullptr) return nullptr;

		String^ selectedCategory = categoryComboBox->SelectedItem->ToString();
		System::Int32 index = 0;

		for each (FoodKgzData::MenuItem ^ item in menuItems) {
			bool match = false;
			if (selectedCategory == L"Все категории") {
				match = true;
			}
			else if (item->category == selectedCategory) {
				match = true;
			}

			if (match) {
				if (index == menuListBox->SelectedIndex) {
					return item;
				}
				index++;
			}
		}
		return nullptr;
	}

	// Обработчики событий
	System::Void FoodKgzForm::categoryComboBox_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		FilterMenuByCategory();
		menuListBox->SelectedIndex = -1;
		labelItemInfo->Text = L"Выберите блюдо из меню";
	}

	System::Void FoodKgzForm::menuListBox_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e) {
		FoodKgzData::MenuItem^ selected = GetSelectedMenuItem();
		if (selected != nullptr) {
			String^ info = selected->name + L"\n\n";
			info += L"Цена: " + selected->price.ToString() + L" сом\n\n";
			info += L"Описание:\n" + selected->description;
			itemDescriptionBox->Text = info;
			labelItemInfo->Text = selected->name + L" - " + selected->price.ToString() + L" сом";
			statusLabel->Text = L"Выбрано: " + selected->name;
		}
		else {
			itemDescriptionBox->Text = L"Выберите блюдо из меню";
			labelItemInfo->Text = L"Выберите блюдо из меню";
		}
	}

	System::Void FoodKgzForm::addButton_Click(System::Object^ sender, System::EventArgs^ e) {
		FoodKgzData::MenuItem^ selected = GetSelectedMenuItem();
		if (selected == nullptr) {
			MessageBox::Show(L"Выберите блюдо из меню!", L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		System::Int32 qty = (System::Int32)quantityUpDown->Value;

		// Проверяем, есть ли уже это блюдо в заказе
		bool found = false;
		for each (FoodKgzData::OrderItem ^ item in currentOrder) {
			if (item->menuItemId == selected->id) {
				item->quantity += qty;
				item->total = item->price * item->quantity;
				found = true;
				break;
			}
		}

		// Если нет, добавляем новое
		if (!found) {
			FoodKgzData::OrderItem^ orderItem = gcnew FoodKgzData::OrderItem();
			orderItem->menuItemId = selected->id;
			orderItem->name = selected->name;
			orderItem->price = selected->price;
			orderItem->quantity = qty;
			orderItem->total = selected->price * qty;
			currentOrder->Add(orderItem);
		}

		UpdateOrderDisplay();
		String^ msg = L"Добавлено: " + selected->name + L" x" + qty.ToString();
		MessageBox::Show(msg, L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}

	System::Void FoodKgzForm::removeButton_Click(System::Object^ sender, System::EventArgs^ e) {
		if (orderListBox->SelectedIndex == -1) {
			MessageBox::Show(L"Выберите позицию из заказа для удаления!", L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		currentOrder->RemoveAt(orderListBox->SelectedIndex);
		UpdateOrderDisplay();
	}

	System::Void FoodKgzForm::clearOrderButton_Click(System::Object^ sender, System::EventArgs^ e) {
		if (currentOrder->Count == 0) {
			MessageBox::Show(L"Заказ уже пуст!", L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		System::Windows::Forms::DialogResult result = MessageBox::Show(L"Очистить весь заказ?", L"Food Kgz", MessageBoxButtons::YesNo, MessageBoxIcon::Question);
		if (result == System::Windows::Forms::DialogResult::Yes) {
			currentOrder->Clear();
			UpdateOrderDisplay();
		}
	}

	System::Void FoodKgzForm::checkoutButton_Click(System::Object^ sender, System::EventArgs^ e) {
		if (currentOrder->Count == 0) {
			MessageBox::Show(L"Заказ пуст! Добавьте блюда в заказ.", L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		// Формирование чека
		String^ receipt = L"================================\n";
		receipt += L"           FOOD KGZ\n";
		receipt += L"================================\n";
		receipt += L"ЧЕК №" + nextOrderId.ToString() + L"\n";
		receipt += L"Дата: " + DateTime::Now.ToString(L"dd.MM.yyyy HH:mm") + L"\n";
		receipt += L"================================\n\n";

		for each (FoodKgzData::OrderItem ^ item in currentOrder) {
			receipt += item->name + L" x" + item->quantity.ToString() + L" = " + item->total.ToString() + L" сом\n";
		}

		receipt += L"\n================================\n";
		receipt += L"ИТОГО: " + totalAmount.ToString() + L" сом\n";
		receipt += L"================================\n";
		receipt += L"\nСпасибо за заказ! Приятного аппетита!";

		MessageBox::Show(receipt, L"Food Kgz - Чек", MessageBoxButtons::OK, MessageBoxIcon::Information);

		// Сохранение заказа в историю
		FoodKgzData::OrderHistory^ history = gcnew FoodKgzData::OrderHistory();
		history->orderId = nextOrderId++;
		history->orderDate = DateTime::Now;
		history->totalAmount = totalAmount;
		history->receiptText = receipt;
		history->items = gcnew List<FoodKgzData::OrderItem^>();
		
		// Копируем элементы заказа
		for each (FoodKgzData::OrderItem ^ item in currentOrder) {
			FoodKgzData::OrderItem^ copyItem = gcnew FoodKgzData::OrderItem();
			copyItem->menuItemId = item->menuItemId;
			copyItem->name = item->name;
			copyItem->price = item->price;
			copyItem->quantity = item->quantity;
			copyItem->total = item->total;
			history->items->Add(copyItem);
		}
		
		orderHistory->Add(history);
		UpdateHistoryDisplay();

		// Попытка сохранить в БД (если подключено)
		if (dbManager != nullptr && dbManager->IsConnected()) {
			dbManager->SaveOrderToDatabase(history);
		}

		// Очистка заказа
		currentOrder->Clear();
		UpdateOrderDisplay();
		statusLabel->Text = L"Заказ оформлен! Добавлен в историю.";
	}

	System::Void FoodKgzForm::saveReceiptButton_Click(System::Object^ sender, System::EventArgs^ e) {
		if (historyListBox->SelectedIndex == -1) {
			MessageBox::Show(L"Выберите заказ из истории для сохранения!", L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		FoodKgzData::OrderHistory^ selectedHistory = orderHistory[historyListBox->SelectedIndex];
		
		if (saveFileDialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
			try {
				System::IO::StreamWriter^ writer = gcnew System::IO::StreamWriter(saveFileDialog->FileName, false, System::Text::Encoding::UTF8);
				
				// Сохраняем чек из истории
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"");
				writer->WriteLine(L"                    FOOD KGZ");
				writer->WriteLine(L"");
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"");
				writer->WriteLine(L"ЧЕК № " + selectedHistory->orderId.ToString());
				writer->WriteLine(L"Дата: " + selectedHistory->orderDate->ToString(L"dd.MM.yyyy"));
				writer->WriteLine(L"Время: " + selectedHistory->orderDate->ToString(L"HH:mm:ss"));
				writer->WriteLine(L"");
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"");
				writer->WriteLine(L"НАИМЕНОВАНИЕ              | КОЛ-ВО | ЦЕНА |   СУММА");
				writer->WriteLine(L"---------------------------------------------------------------");

				for each (FoodKgzData::OrderItem ^ item in selectedHistory->items) {
					String^ name = item->name;
					if (name->Length > 25) name = name->Substring(0, 22) + L"...";
					
					String^ qty = item->quantity.ToString();
					String^ price = item->price.ToString();
					String^ total = item->total.ToString();
					
					// Форматирование строки с выравниванием
					String^ line = name->PadRight(25) + L" | " + qty->PadLeft(6) + L" | " + 
						price->PadLeft(5) + L" | " + total->PadLeft(10) + L" сом";
					writer->WriteLine(line);
				}

				writer->WriteLine(L"");
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"");
				writer->WriteLine(L"ИТОГО: " + selectedHistory->totalAmount.ToString() + L" сом");
				writer->WriteLine(L"");
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"");
				writer->WriteLine(L"        Спасибо за заказ! Приятного аппетита!");
				writer->WriteLine(L"");
				writer->WriteLine(L"        Ресторан Food Kgz");
				writer->WriteLine(L"        Телефон: +996 (XXX) XX-XX-XX");
				writer->WriteLine(L"");
				writer->WriteLine(L"================================================================");
				
				writer->Close();
				
				MessageBox::Show(L"Чек успешно сохранен в файл:\n" + saveFileDialog->FileName, 
					L"Food Kgz - Чек сохранен", MessageBoxButtons::OK, MessageBoxIcon::Information);
				statusLabel->Text = L"Чек сохранен из истории заказов";
			}
			catch (Exception^ ex) {
				MessageBox::Show(L"Ошибка при сохранении чека:\n" + ex->Message, 
					L"Food Kgz - Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	}

	// Дополнительные функции
	void FoodKgzForm::SearchInMenu(String^ searchText) {
		if (searchText == nullptr || searchText->Length == 0) {
			FilterMenuByCategory();
			return;
		}

		menuListBox->Items->Clear();
		String^ lowerSearch = searchText->ToLower();

		for each (FoodKgzData::MenuItem ^ item in menuItems) {
			if (item->name->ToLower()->Contains(lowerSearch) || 
				item->description->ToLower()->Contains(lowerSearch)) {
				String^ displayText = item->name + L" - " + item->price.ToString() + L" сом";
				menuListBox->Items->Add(displayText);
			}
		}
	}

	void FoodKgzForm::ShowOrderStatistics() {
		if (currentOrder->Count == 0) {
			MessageBox::Show(L"Заказ пуст! Нет статистики.", L"Food Kgz - Статистика", 
				MessageBoxButtons::OK, MessageBoxIcon::Information);
			return;
		}

		System::Int32 totalItems = GetOrderItemCount();
		System::Double total = CalculateOrderTotal();
		System::Double average = total / totalItems;

		String^ stats = L"СТАТИСТИКА ЗАКАЗА\n";
		stats += L"================================\n";
		stats += L"Позиций в заказе: " + totalItems.ToString() + L"\n";
		stats += L"Общая сумма: " + total.ToString() + L" сом\n";
		stats += L"Средняя цена: " + average.ToString(L"F2") + L" сом\n";
		stats += L"================================\n";

		MessageBox::Show(stats, L"Food Kgz - Статистика", MessageBoxButtons::OK, MessageBoxIcon::Information);
	}

	void FoodKgzForm::ExportMenuToFile() {
		SaveFileDialog^ dialog = gcnew SaveFileDialog();
		dialog->Filter = L"Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
		dialog->Title = L"Экспорт меню";
		dialog->FileName = L"Меню_FoodKgz_" + DateTime::Now.ToString(L"yyyyMMdd") + L".txt";

		if (dialog->ShowDialog() == System::Windows::Forms::DialogResult::OK) {
			try {
				System::IO::StreamWriter^ writer = gcnew System::IO::StreamWriter(dialog->FileName, false, System::Text::Encoding::UTF8);
				
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"                    МЕНЮ FOOD KGZ");
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"");
				writer->WriteLine(L"Дата экспорта: " + DateTime::Now.ToString(L"dd.MM.yyyy HH:mm"));
				writer->WriteLine(L"");
				writer->WriteLine(L"================================================================");
				writer->WriteLine(L"");

				String^ currentCategory = L"";
				for each (FoodKgzData::MenuItem ^ item in menuItems) {
					if (item->category != currentCategory) {
						currentCategory = item->category;
						writer->WriteLine(L"");
						writer->WriteLine(L"--- " + currentCategory + L" ---");
						writer->WriteLine(L"");
					}
					writer->WriteLine(item->name + L" - " + item->price.ToString() + L" сом");
					writer->WriteLine(L"  " + item->description);
					writer->WriteLine(L"");
				}

				writer->WriteLine(L"================================================================");
				writer->Close();

				MessageBox::Show(L"Меню успешно экспортировано в файл:\n" + dialog->FileName, 
					L"Food Kgz - Экспорт", MessageBoxButtons::OK, MessageBoxIcon::Information);
			}
			catch (Exception^ ex) {
				MessageBox::Show(L"Ошибка при экспорте меню:\n" + ex->Message, 
					L"Food Kgz - Ошибка", MessageBoxButtons::OK, MessageBoxIcon::Error);
			}
		}
	}

	System::Double FoodKgzForm::CalculateOrderTotal() {
		System::Double total = 0.0;
		for each (FoodKgzData::OrderItem ^ item in currentOrder) {
			total += item->total;
		}
		return total;
	}

	System::Int32 FoodKgzForm::GetOrderItemCount() {
		System::Int32 count = 0;
		for each (FoodKgzData::OrderItem ^ item in currentOrder) {
			count += item->quantity;
		}
		return count;
	}

	// Обработчики событий для пользовательских кнопок (можно редактировать логику)
	System::Void FoodKgzForm::customButton1_Click(System::Object^ sender, System::EventArgs^ e) {
		// TODO: Добавьте свою логику здесь
		// Пример: MessageBox::Show(L"Кнопка 1 нажата!", L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
		// Пример: customTextBox1->Text = L"Текст изменен!";
		// Пример: customLabel1->Text = L"Метка обновлена!";
		// Пример: customPictureBox1->Image = System::Drawing::Image::FromFile(L"путь_к_изображению.jpg");
	}

	System::Void FoodKgzForm::customButton2_Click(System::Object^ sender, System::EventArgs^ e) {
		// TODO: Добавьте свою логику здесь
		// Пример: MessageBox::Show(L"Кнопка 2 нажата!", L"Food Kgz", MessageBoxButtons::OK, MessageBoxIcon::Information);
		// Пример: customRichTextBox1->Text = L"Многострочный текст\nСтрока 2\nСтрока 3";
		// Пример: customLabel2->ForeColor = System::Drawing::Color::Red;
	}

	// Обработчик для customPictureBox1 (добавлен через конструктор)
	System::Void FoodKgzForm::customPictureBox1_Click(System::Object^ sender, System::EventArgs^ e) {
		// TODO: Добавьте логику при клике на изображение
		// Пример: OpenFileDialog^ dialog = gcnew OpenFileDialog();
		//         dialog->Filter = L"Изображения (*.jpg;*.png)|*.jpg;*.png";
		//         if (dialog->ShowDialog() == DialogResult::OK) {
		//             customPictureBox1->Image = System::Drawing::Image::FromFile(dialog->FileName);
		//         }
	}

	// Обработчики для новых элементов
	System::Void FoodKgzForm::searchButton_Click(System::Object^ sender, System::EventArgs^ e) {
		if (searchTextBox->Text->Length > 0) {
			SearchInMenu(searchTextBox->Text);
			statusLabel->Text = L"Поиск выполнен: " + searchTextBox->Text;
		}
		else {
			FilterMenuByCategory();
			statusLabel->Text = L"Поиск очищен";
		}
	}

	System::Void FoodKgzForm::searchTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e) {
		// Автоматический поиск при вводе
		if (searchTextBox->Text->Length > 0) {
			SearchInMenu(searchTextBox->Text);
		}
		else {
			FilterMenuByCategory();
		}
	}

	System::Void FoodKgzForm::statisticsButton_Click(System::Object^ sender, System::EventArgs^ e) {
		ShowOrderStatistics();
		statusLabel->Text = L"Статистика заказа показана";
	}

	System::Void FoodKgzForm::exportMenuButton_Click(System::Object^ sender, System::EventArgs^ e) {
		ExportMenuToFile();
		statusLabel->Text = L"Меню экспортировано";
	}

	void FoodKgzForm::UpdateHistoryDisplay() {
		historyListBox->Items->Clear();
		for each (FoodKgzData::OrderHistory ^ history in orderHistory) {
			String^ displayText = L"Заказ №" + history->orderId.ToString() + L" | " + 
				history->orderDate->ToString(L"dd.MM.yyyy HH:mm") + L" | " + 
				history->totalAmount.ToString() + L" сом";
			historyListBox->Items->Add(displayText);
		}
	}
}
