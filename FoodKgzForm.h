#pragma once

#include "DataModels.h"
#include "DatabaseManager.h"

namespace FoodKgz {

	using namespace System;
	using namespace System::ComponentModel;
	using namespace System::Collections;
	using namespace System::Windows::Forms;
	using namespace System::Data;
	using namespace System::Drawing;
	using namespace System::Collections::Generic;

	public ref class FoodKgzForm : public System::Windows::Forms::Form
	{
	public:
		FoodKgzForm(void)
		{
			// Инициализация переменных ПЕРЕД вызовом InitializeComponent
			menuItems = gcnew List<FoodKgzData::MenuItem^>();
			currentOrder = gcnew List<FoodKgzData::OrderItem^>();
			orderHistory = gcnew List<FoodKgzData::OrderHistory^>();
			nextOrderId = 1;
			totalAmount = 0.0;
			dbManager = gcnew DatabaseManager(); // Инициализация менеджера БД (работает и без MySQL)
			
			InitializeComponent();
			InitializeCustomData();
		}

	protected:
		~FoodKgzForm()
		{
			if (components)
			{
				delete components;
			}
		}

	private:
		// Стандартные элементы формы
		System::Windows::Forms::ListBox^ menuListBox;
		System::Windows::Forms::ListBox^ orderListBox;

		System::Windows::Forms::Label^ labelMenu;
		System::Windows::Forms::Label^ labelOrder;
		System::Windows::Forms::Button^ addButton;
		System::Windows::Forms::Button^ removeButton;
		System::Windows::Forms::Button^ clearOrderButton;
		System::Windows::Forms::Button^ checkoutButton;
		System::Windows::Forms::Button^ saveReceiptButton;
		System::Windows::Forms::Label^ totalLabel;
		System::Windows::Forms::NumericUpDown^ quantityUpDown;
		System::Windows::Forms::Label^ labelQty;
		System::Windows::Forms::Label^ labelItemInfo;
		System::Windows::Forms::ComboBox^ categoryComboBox;
		System::Windows::Forms::Label^ labelCategory;
		System::Windows::Forms::SaveFileDialog^ saveFileDialog;
		System::ComponentModel::Container^ components;

		// Дополнительные элементы для полноценного конструктора






		// Новые элементы для улучшенного дизайна
		System::Windows::Forms::Panel^ headerPanel;
		System::Windows::Forms::Label^ labelRestaurantName;
		System::Windows::Forms::Panel^ menuPanel;
		System::Windows::Forms::Panel^ orderPanel;
		System::Windows::Forms::Panel^ actionPanel;
		System::Windows::Forms::TextBox^ searchTextBox;
		System::Windows::Forms::Button^ searchButton;
		System::Windows::Forms::Button^ statisticsButton;
		System::Windows::Forms::Button^ exportMenuButton;
		System::Windows::Forms::GroupBox^ menuGroupBox;
		System::Windows::Forms::GroupBox^ orderGroupBox;
		System::Windows::Forms::RichTextBox^ itemDescriptionBox;
		System::Windows::Forms::Label^ labelSearch;
		System::Windows::Forms::Label^ labelDescription;
		System::Windows::Forms::ListBox^ historyListBox;
		System::Windows::Forms::Label^ labelHistory;
		System::Windows::Forms::GroupBox^ historyGroupBox;
		System::Windows::Forms::StatusStrip^ statusStrip;
		System::Windows::Forms::ToolStripStatusLabel^ statusLabel;





		
		// Элементы для работы с текстом и изображениями (можно добавлять через конструктор)
		System::Windows::Forms::Label^ customLabel1;
		System::Windows::Forms::Label^ customLabel2;
		System::Windows::Forms::Panel^ mainDesignArea;











		// Пользовательские переменные
		List<FoodKgzData::MenuItem^>^ menuItems;
		List<FoodKgzData::OrderItem^>^ currentOrder;
		List<FoodKgzData::OrderHistory^>^ orderHistory;
		System::Int32 nextOrderId;
		DatabaseManager^ dbManager; // Опциональное подключение к MySQL







		   System::Double totalAmount;

#pragma region Windows Form Designer generated code
	private: System::Void InitializeComponent() {
		this->menuListBox = (gcnew System::Windows::Forms::ListBox());
		this->orderListBox = (gcnew System::Windows::Forms::ListBox());
		this->labelMenu = (gcnew System::Windows::Forms::Label());
		this->labelOrder = (gcnew System::Windows::Forms::Label());
		this->addButton = (gcnew System::Windows::Forms::Button());
		this->removeButton = (gcnew System::Windows::Forms::Button());
		this->clearOrderButton = (gcnew System::Windows::Forms::Button());
		this->checkoutButton = (gcnew System::Windows::Forms::Button());
		this->saveReceiptButton = (gcnew System::Windows::Forms::Button());
		this->totalLabel = (gcnew System::Windows::Forms::Label());
		this->quantityUpDown = (gcnew System::Windows::Forms::NumericUpDown());
		this->labelQty = (gcnew System::Windows::Forms::Label());
		this->labelItemInfo = (gcnew System::Windows::Forms::Label());
		this->categoryComboBox = (gcnew System::Windows::Forms::ComboBox());
		this->labelCategory = (gcnew System::Windows::Forms::Label());
		this->saveFileDialog = (gcnew System::Windows::Forms::SaveFileDialog());
		this->customLabel1 = (gcnew System::Windows::Forms::Label());
		this->customLabel2 = (gcnew System::Windows::Forms::Label());
		this->mainDesignArea = (gcnew System::Windows::Forms::Panel());
		this->headerPanel = (gcnew System::Windows::Forms::Panel());
		this->labelRestaurantName = (gcnew System::Windows::Forms::Label());
		this->menuPanel = (gcnew System::Windows::Forms::Panel());
		this->orderPanel = (gcnew System::Windows::Forms::Panel());
		this->actionPanel = (gcnew System::Windows::Forms::Panel());
		this->searchTextBox = (gcnew System::Windows::Forms::TextBox());
		this->searchButton = (gcnew System::Windows::Forms::Button());
		this->statisticsButton = (gcnew System::Windows::Forms::Button());
		this->exportMenuButton = (gcnew System::Windows::Forms::Button());
		this->menuGroupBox = (gcnew System::Windows::Forms::GroupBox());
		this->orderGroupBox = (gcnew System::Windows::Forms::GroupBox());
		this->itemDescriptionBox = (gcnew System::Windows::Forms::RichTextBox());
		this->labelSearch = (gcnew System::Windows::Forms::Label());
		this->labelDescription = (gcnew System::Windows::Forms::Label());
		this->historyListBox = (gcnew System::Windows::Forms::ListBox());
		this->labelHistory = (gcnew System::Windows::Forms::Label());
		this->historyGroupBox = (gcnew System::Windows::Forms::GroupBox());
		this->statusStrip = (gcnew System::Windows::Forms::StatusStrip());
		this->statusLabel = (gcnew System::Windows::Forms::ToolStripStatusLabel());
		(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->quantityUpDown))->BeginInit();
		this->statusStrip->SuspendLayout();
		this->SuspendLayout();
		// 
		// menuListBox
		// 
		this->menuListBox->BackColor = System::Drawing::Color::White;
		this->menuListBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->menuListBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
		this->menuListBox->FormattingEnabled = true;
		this->menuListBox->ItemHeight = 20;
		this->menuListBox->Location = System::Drawing::Point(10, 25);
		this->menuListBox->Name = L"menuListBox";
		this->menuListBox->Size = System::Drawing::Size(340, 320);
		this->menuListBox->TabIndex = 4;
		this->menuListBox->SelectedIndexChanged += gcnew System::EventHandler(this, &FoodKgzForm::menuListBox_SelectedIndexChanged);
		// 
		// orderListBox
		// 
		this->orderListBox->BackColor = System::Drawing::Color::White;
		this->orderListBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->orderListBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 11, System::Drawing::FontStyle::Regular));
		this->orderListBox->FormattingEnabled = true;
		this->orderListBox->ItemHeight = 24;
		this->orderListBox->Location = System::Drawing::Point(10, 25);
		this->orderListBox->Name = L"orderListBox";
		this->orderListBox->Size = System::Drawing::Size(560, 320);
		this->orderListBox->TabIndex = 10;
		// 
		// labelMenu
		// 
		this->labelMenu->AutoSize = true;
		this->labelMenu->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->labelMenu->Location = System::Drawing::Point(10, 5);
		this->labelMenu->Name = L"labelMenu";
		this->labelMenu->Size = System::Drawing::Size(47, 15);
		this->labelMenu->TabIndex = 3;
		this->labelMenu->Text = L"Меню:";
		// 
		// labelOrder
		// 
		this->labelOrder->AutoSize = true;
		this->labelOrder->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->labelOrder->Location = System::Drawing::Point(10, 5);
		this->labelOrder->Name = L"labelOrder";
		this->labelOrder->Size = System::Drawing::Size(50, 15);
		this->labelOrder->TabIndex = 9;
		this->labelOrder->Text = L"Заказ:";
		// 
		// addButton
		// 
		this->addButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(70)), static_cast<System::Int32>(static_cast<System::Byte>(130)),
			static_cast<System::Int32>(static_cast<System::Byte>(180)));
		this->addButton->FlatAppearance->BorderSize = 0;
		this->addButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)),
			static_cast<System::Int32>(static_cast<System::Byte>(149)), static_cast<System::Int32>(static_cast<System::Byte>(237)));
		this->addButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->addButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
		this->addButton->ForeColor = System::Drawing::Color::White;
		this->addButton->Location = System::Drawing::Point(10, 520);
		this->addButton->Name = L"addButton";
		this->addButton->Size = System::Drawing::Size(150, 45);
		this->addButton->TabIndex = 8;
		this->addButton->Text = L"➕ Добавить";
		this->addButton->UseVisualStyleBackColor = false;
		this->addButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::addButton_Click);
		// 
		// removeButton
		// 
		this->removeButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(220)), static_cast<System::Int32>(static_cast<System::Byte>(20)),
			static_cast<System::Int32>(static_cast<System::Byte>(60)));
		this->removeButton->FlatAppearance->BorderSize = 0;
		this->removeButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
			static_cast<System::Int32>(static_cast<System::Byte>(69)), static_cast<System::Int32>(static_cast<System::Byte>(0)));
		this->removeButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->removeButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->removeButton->ForeColor = System::Drawing::Color::White;
		this->removeButton->Location = System::Drawing::Point(10, 430);
		this->removeButton->Name = L"removeButton";
		this->removeButton->Size = System::Drawing::Size(120, 40);
		this->removeButton->TabIndex = 11;
		this->removeButton->Text = L"❌ Удалить";
		this->removeButton->UseVisualStyleBackColor = false;
		this->removeButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::removeButton_Click);
		// 
		// clearOrderButton
		// 
		this->clearOrderButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
			static_cast<System::Int32>(static_cast<System::Byte>(140)), static_cast<System::Int32>(static_cast<System::Byte>(0)));
		this->clearOrderButton->FlatAppearance->BorderSize = 0;
		this->clearOrderButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
			static_cast<System::Int32>(static_cast<System::Byte>(165)), static_cast<System::Int32>(static_cast<System::Byte>(0)));
		this->clearOrderButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->clearOrderButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->clearOrderButton->ForeColor = System::Drawing::Color::White;
		this->clearOrderButton->Location = System::Drawing::Point(140, 430);
		this->clearOrderButton->Name = L"clearOrderButton";
		this->clearOrderButton->Size = System::Drawing::Size(120, 40);
		this->clearOrderButton->TabIndex = 12;
		this->clearOrderButton->Text = L"🗑️ Очистить";
		this->clearOrderButton->UseVisualStyleBackColor = false;
		this->clearOrderButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::clearOrderButton_Click);
		// 
		// checkoutButton
		// 
		this->checkoutButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(34)), static_cast<System::Int32>(static_cast<System::Byte>(139)),
			static_cast<System::Int32>(static_cast<System::Byte>(34)));
		this->checkoutButton->FlatAppearance->BorderSize = 0;
		this->checkoutButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(50)),
			static_cast<System::Int32>(static_cast<System::Byte>(205)), static_cast<System::Int32>(static_cast<System::Byte>(50)));
		this->checkoutButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->checkoutButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 12, System::Drawing::FontStyle::Bold));
		this->checkoutButton->ForeColor = System::Drawing::Color::White;
		this->checkoutButton->Location = System::Drawing::Point(10, 120);
		this->checkoutButton->Name = L"checkoutButton";
		this->checkoutButton->Size = System::Drawing::Size(180, 50);
		this->checkoutButton->TabIndex = 14;
		this->checkoutButton->Text = L"💳 Оформить заказ";
		this->checkoutButton->UseVisualStyleBackColor = false;
		this->checkoutButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::checkoutButton_Click);
		// 
		// saveReceiptButton
		// 
		this->saveReceiptButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(138)),
			static_cast<System::Int32>(static_cast<System::Byte>(43)), static_cast<System::Int32>(static_cast<System::Byte>(226)));
		this->saveReceiptButton->FlatAppearance->BorderSize = 0;
		this->saveReceiptButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(148)),
			static_cast<System::Int32>(static_cast<System::Byte>(0)), static_cast<System::Int32>(static_cast<System::Byte>(211)));
		this->saveReceiptButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->saveReceiptButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
		this->saveReceiptButton->ForeColor = System::Drawing::Color::White;
		this->saveReceiptButton->Location = System::Drawing::Point(10, 180);
		this->saveReceiptButton->Name = L"saveReceiptButton";
		this->saveReceiptButton->Size = System::Drawing::Size(180, 40);
		this->saveReceiptButton->TabIndex = 15;
		this->saveReceiptButton->Text = L"💾 Сохранить чек";
		this->saveReceiptButton->UseVisualStyleBackColor = false;
		this->saveReceiptButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::saveReceiptButton_Click);
		// 
		// totalLabel
		// 
		this->totalLabel->AutoSize = true;
		this->totalLabel->Font = (gcnew System::Drawing::Font(L"Arial", 14, System::Drawing::FontStyle::Bold));
		this->totalLabel->ForeColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(34)), static_cast<System::Int32>(static_cast<System::Byte>(139)),
			static_cast<System::Int32>(static_cast<System::Byte>(34)));
		this->totalLabel->Location = System::Drawing::Point(10, 480);
		this->totalLabel->Name = L"totalLabel";
		this->totalLabel->Size = System::Drawing::Size(250, 35);
		this->totalLabel->TabIndex = 13;
		this->totalLabel->Text = L"💰 ИТОГО: 0 сом";
		// 
		// quantityUpDown
		// 
		this->quantityUpDown->Location = System::Drawing::Point(170, 530);
		this->quantityUpDown->Maximum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 10, 0, 0, 0 });
		this->quantityUpDown->Minimum = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
		this->quantityUpDown->Name = L"quantityUpDown";
		this->quantityUpDown->Size = System::Drawing::Size(100, 22);
		this->quantityUpDown->TabIndex = 7;
		this->quantityUpDown->Value = System::Decimal(gcnew cli::array< System::Int32 >(4) { 1, 0, 0, 0 });
		// 
		// labelQty
		// 
		this->labelQty->AutoSize = true;
		this->labelQty->Location = System::Drawing::Point(170, 510);
		this->labelQty->Name = L"labelQty";
		this->labelQty->Size = System::Drawing::Size(88, 15);
		this->labelQty->TabIndex = 6;
		this->labelQty->Text = L"Количество:";
		// 
		// labelItemInfo
		// 
		this->labelItemInfo->AutoSize = true;
		this->labelItemInfo->Location = System::Drawing::Point(10, 570);
		this->labelItemInfo->Name = L"labelItemInfo";
		this->labelItemInfo->Size = System::Drawing::Size(174, 15);
		this->labelItemInfo->TabIndex = 5;
		this->labelItemInfo->Text = L"Выберите блюдо из меню";
		// 
		// categoryComboBox
		// 
		this->categoryComboBox->DropDownStyle = System::Windows::Forms::ComboBoxStyle::DropDownList;
		this->categoryComboBox->Location = System::Drawing::Point(10, 60);
		this->categoryComboBox->Name = L"categoryComboBox";
		this->categoryComboBox->Size = System::Drawing::Size(200, 24);
		this->categoryComboBox->TabIndex = 2;
		this->categoryComboBox->SelectedIndexChanged += gcnew System::EventHandler(this, &FoodKgzForm::categoryComboBox_SelectedIndexChanged);
		// 
		// labelCategory
		// 
		this->labelCategory->AutoSize = true;
		this->labelCategory->Location = System::Drawing::Point(10, 40);
		this->labelCategory->Name = L"labelCategory";
		this->labelCategory->Size = System::Drawing::Size(78, 15);
		this->labelCategory->TabIndex = 1;
		this->labelCategory->Text = L"Категория:";
		// 
		// saveFileDialog
		// 
		this->saveFileDialog->Filter = L"Текстовые файлы (*.txt)|*.txt|Все файлы (*.*)|*.*";
		this->saveFileDialog->Title = L"Сохранить чек";
		// 
		// customLabel1
		// 
		this->customLabel1->AutoSize = true;
		this->customLabel1->Location = System::Drawing::Point(680, 380);
		this->customLabel1->Name = L"customLabel1";
		this->customLabel1->Size = System::Drawing::Size(0, 16);
		this->customLabel1->TabIndex = 33;
		this->customLabel1->Visible = false;
		// 
		// customLabel2
		// 
		this->customLabel2->AutoSize = true;
		this->customLabel2->Location = System::Drawing::Point(680, 410);
		this->customLabel2->Name = L"customLabel2";
		this->customLabel2->Size = System::Drawing::Size(0, 16);
		this->customLabel2->TabIndex = 34;
		this->customLabel2->Visible = false;
		// 
		// statusStrip
		// 
		this->statusStrip->ImageScalingSize = System::Drawing::Size(20, 20);
		this->statusStrip->Items->AddRange(gcnew cli::array< System::Windows::Forms::ToolStripItem^  >(1) { this->statusLabel });
		this->statusStrip->Dock = System::Windows::Forms::DockStyle::Bottom;
		this->statusStrip->Name = L"statusStrip";
		this->statusStrip->Size = System::Drawing::Size(1500, 26);
		this->statusStrip->TabIndex = 26;
		this->statusStrip->Text = L"statusStrip";
		// 
		// statusLabel
		// 
		this->statusLabel->Name = L"statusLabel";
		this->statusLabel->Size = System::Drawing::Size(121, 20);
		this->statusLabel->Text = L"Готово к работе";
		// 
		// headerPanel
		// 
		this->headerPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(220)), static_cast<System::Int32>(static_cast<System::Byte>(20)),
			static_cast<System::Int32>(static_cast<System::Byte>(60)));
		this->headerPanel->Dock = System::Windows::Forms::DockStyle::Top;
		this->headerPanel->Location = System::Drawing::Point(0, 0);
		this->headerPanel->Name = L"headerPanel";
		this->headerPanel->Size = System::Drawing::Size(1920, 80);
		this->headerPanel->TabIndex = 100;
		// 
		// labelRestaurantName
		// 
		this->labelRestaurantName->AutoSize = true;
		this->labelRestaurantName->Font = (gcnew System::Drawing::Font(L"Arial", 28, System::Drawing::FontStyle::Bold));
		this->labelRestaurantName->ForeColor = System::Drawing::Color::White;
		this->labelRestaurantName->Location = System::Drawing::Point(20, 15);
		this->labelRestaurantName->Name = L"labelRestaurantName";
		this->labelRestaurantName->Size = System::Drawing::Size(320, 44);
		this->labelRestaurantName->TabIndex = 101;
		this->labelRestaurantName->Text = L"🍽️ FOOD KGZ";
		// 
		// menuPanel
		// 
		this->menuPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(253)),
			static_cast<System::Int32>(static_cast<System::Byte>(245)));
		this->menuPanel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->menuPanel->Location = System::Drawing::Point(20, 100);
		this->menuPanel->Name = L"menuPanel";
		this->menuPanel->Size = System::Drawing::Size(400, 600);
		this->menuPanel->TabIndex = 102;
		// 
		// orderPanel
		// 
		this->orderPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(253)),
			static_cast<System::Int32>(static_cast<System::Byte>(245)));
		this->orderPanel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->orderPanel->Location = System::Drawing::Point(440, 100);
		this->orderPanel->Name = L"orderPanel";
		this->orderPanel->Size = System::Drawing::Size(600, 600);
		this->orderPanel->TabIndex = 103;
		// 
		// actionPanel
		// 
		this->actionPanel->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(240)), static_cast<System::Int32>(static_cast<System::Byte>(248)),
			static_cast<System::Int32>(static_cast<System::Byte>(255)));
		this->actionPanel->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->actionPanel->Location = System::Drawing::Point(1060, 100);
		this->actionPanel->Name = L"actionPanel";
		this->actionPanel->Size = System::Drawing::Size(400, 600);
		this->actionPanel->TabIndex = 104;
		// 
		// searchTextBox
		// 
		this->searchTextBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10));
		this->searchTextBox->Location = System::Drawing::Point(10, 30);
		this->searchTextBox->Name = L"searchTextBox";
		this->searchTextBox->Size = System::Drawing::Size(250, 26);
		this->searchTextBox->TabIndex = 105;
		this->searchTextBox->TextChanged += gcnew System::EventHandler(this, &FoodKgzForm::searchTextBox_TextChanged);
		// 
		// searchButton
		// 
		this->searchButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(70)), static_cast<System::Int32>(static_cast<System::Byte>(130)),
			static_cast<System::Int32>(static_cast<System::Byte>(180)));
		this->searchButton->FlatAppearance->BorderSize = 0;
		this->searchButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(100)),
			static_cast<System::Int32>(static_cast<System::Byte>(149)), static_cast<System::Int32>(static_cast<System::Byte>(237)));
		this->searchButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->searchButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->searchButton->ForeColor = System::Drawing::Color::White;
		this->searchButton->Location = System::Drawing::Point(270, 30);
		this->searchButton->Name = L"searchButton";
		this->searchButton->Size = System::Drawing::Size(100, 26);
		this->searchButton->TabIndex = 106;
		this->searchButton->Text = L"🔍 Поиск";
		this->searchButton->UseVisualStyleBackColor = false;
		this->searchButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::searchButton_Click);
		// 
		// statisticsButton
		// 
		this->statisticsButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(138)), static_cast<System::Int32>(static_cast<System::Byte>(43)),
			static_cast<System::Int32>(static_cast<System::Byte>(226)));
		this->statisticsButton->FlatAppearance->BorderSize = 0;
		this->statisticsButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(148)),
			static_cast<System::Int32>(static_cast<System::Byte>(0)), static_cast<System::Int32>(static_cast<System::Byte>(211)));
		this->statisticsButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->statisticsButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->statisticsButton->ForeColor = System::Drawing::Color::White;
		this->statisticsButton->Location = System::Drawing::Point(10, 20);
		this->statisticsButton->Name = L"statisticsButton";
		this->statisticsButton->Size = System::Drawing::Size(180, 40);
		this->statisticsButton->TabIndex = 107;
		this->statisticsButton->Text = L"📊 Статистика";
		this->statisticsButton->UseVisualStyleBackColor = false;
		this->statisticsButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::statisticsButton_Click);
		// 
		// exportMenuButton
		// 
		this->exportMenuButton->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)), static_cast<System::Int32>(static_cast<System::Byte>(140)),
			static_cast<System::Int32>(static_cast<System::Byte>(0)));
		this->exportMenuButton->FlatAppearance->BorderSize = 0;
		this->exportMenuButton->FlatAppearance->MouseOverBackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(255)),
			static_cast<System::Int32>(static_cast<System::Byte>(165)), static_cast<System::Int32>(static_cast<System::Byte>(0)));
		this->exportMenuButton->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
		this->exportMenuButton->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->exportMenuButton->ForeColor = System::Drawing::Color::White;
		this->exportMenuButton->Location = System::Drawing::Point(10, 70);
		this->exportMenuButton->Name = L"exportMenuButton";
		this->exportMenuButton->Size = System::Drawing::Size(180, 40);
		this->exportMenuButton->TabIndex = 108;
		this->exportMenuButton->Text = L"📤 Экспорт меню";
		this->exportMenuButton->UseVisualStyleBackColor = false;
		this->exportMenuButton->Click += gcnew System::EventHandler(this, &FoodKgzForm::exportMenuButton_Click);
		// 
		// menuGroupBox
		// 
		this->menuGroupBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
		this->menuGroupBox->Location = System::Drawing::Point(10, 70);
		this->menuGroupBox->Name = L"menuGroupBox";
		this->menuGroupBox->Size = System::Drawing::Size(360, 350);
		this->menuGroupBox->TabIndex = 109;
		this->menuGroupBox->TabStop = false;
		this->menuGroupBox->Text = L"Меню ресторана";
		// 
		// orderGroupBox
		// 
		this->orderGroupBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
		this->orderGroupBox->Location = System::Drawing::Point(10, 70);
		this->orderGroupBox->Name = L"orderGroupBox";
		this->orderGroupBox->Size = System::Drawing::Size(580, 350);
		this->orderGroupBox->TabIndex = 110;
		this->orderGroupBox->TabStop = false;
		this->orderGroupBox->Text = L"Ваш заказ";
		// 
		// itemDescriptionBox
		// 
		this->itemDescriptionBox->BackColor = System::Drawing::Color::White;
		this->itemDescriptionBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->itemDescriptionBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
		this->itemDescriptionBox->Location = System::Drawing::Point(10, 430);
		this->itemDescriptionBox->Name = L"itemDescriptionBox";
		this->itemDescriptionBox->ReadOnly = true;
		this->itemDescriptionBox->Size = System::Drawing::Size(360, 80);
		this->itemDescriptionBox->TabIndex = 111;
		this->itemDescriptionBox->Text = L"";
		// 
		// labelSearch
		// 
		this->labelSearch->AutoSize = true;
		this->labelSearch->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->labelSearch->Location = System::Drawing::Point(10, 10);
		this->labelSearch->Name = L"labelSearch";
		this->labelSearch->Size = System::Drawing::Size(50, 15);
		this->labelSearch->TabIndex = 112;
		this->labelSearch->Text = L"Поиск:";
		// 
		// labelDescription
		// 
		this->labelDescription->AutoSize = true;
		this->labelDescription->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->labelDescription->Location = System::Drawing::Point(10, 410);
		this->labelDescription->Name = L"labelDescription";
		this->labelDescription->Size = System::Drawing::Size(75, 15);
		this->labelDescription->TabIndex = 113;
		this->labelDescription->Text = L"Описание:";
		// 
		// historyListBox
		// 
		this->historyListBox->BackColor = System::Drawing::Color::White;
		this->historyListBox->BorderStyle = System::Windows::Forms::BorderStyle::FixedSingle;
		this->historyListBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9));
		this->historyListBox->FormattingEnabled = true;
		this->historyListBox->ItemHeight = 18;
		this->historyListBox->Location = System::Drawing::Point(10, 25);
		this->historyListBox->Name = L"historyListBox";
		this->historyListBox->Size = System::Drawing::Size(360, 350);
		this->historyListBox->TabIndex = 114;
		// 
		// labelHistory
		// 
		this->labelHistory->AutoSize = true;
		this->labelHistory->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 9, System::Drawing::FontStyle::Bold));
		this->labelHistory->Location = System::Drawing::Point(10, 5);
		this->labelHistory->Name = L"labelHistory";
		this->labelHistory->Size = System::Drawing::Size(115, 15);
		this->labelHistory->TabIndex = 115;
		this->labelHistory->Text = L"История заказов:";
		// 
		// historyGroupBox
		// 
		this->historyGroupBox->Font = (gcnew System::Drawing::Font(L"Microsoft Sans Serif", 10, System::Drawing::FontStyle::Bold));
		this->historyGroupBox->Location = System::Drawing::Point(10, 230);
		this->historyGroupBox->Name = L"historyGroupBox";
		this->historyGroupBox->Size = System::Drawing::Size(360, 360);
		this->historyGroupBox->TabIndex = 116;
		this->historyGroupBox->TabStop = false;
		this->historyGroupBox->Text = L"История заказов";
		// 
		// FoodKgzForm
		// 
		this->AutoScroll = false;
		this->BackColor = System::Drawing::Color::FromArgb(static_cast<System::Int32>(static_cast<System::Byte>(245)), static_cast<System::Int32>(static_cast<System::Byte>(250)),
			static_cast<System::Int32>(static_cast<System::Byte>(255)));
		this->ClientSize = System::Drawing::Size(1500, 800);
		this->WindowState = System::Windows::Forms::FormWindowState::Normal;
		// Добавление элементов в панели
		this->headerPanel->Controls->Add(this->labelRestaurantName);
		this->menuPanel->Controls->Add(this->labelSearch);
		this->menuPanel->Controls->Add(this->searchTextBox);
		this->menuPanel->Controls->Add(this->searchButton);
		this->menuPanel->Controls->Add(this->labelCategory);
		this->menuPanel->Controls->Add(this->categoryComboBox);
		this->menuPanel->Controls->Add(this->menuGroupBox);
		this->menuGroupBox->Controls->Add(this->labelMenu);
		this->menuGroupBox->Controls->Add(this->menuListBox);
		this->menuPanel->Controls->Add(this->labelDescription);
		this->menuPanel->Controls->Add(this->itemDescriptionBox);
		this->menuPanel->Controls->Add(this->labelItemInfo);
		this->menuPanel->Controls->Add(this->labelQty);
		this->menuPanel->Controls->Add(this->quantityUpDown);
		this->menuPanel->Controls->Add(this->addButton);
		this->orderPanel->Controls->Add(this->orderGroupBox);
		this->orderGroupBox->Controls->Add(this->labelOrder);
		this->orderGroupBox->Controls->Add(this->orderListBox);
		this->orderPanel->Controls->Add(this->removeButton);
		this->orderPanel->Controls->Add(this->clearOrderButton);
		this->orderPanel->Controls->Add(this->totalLabel);
		this->actionPanel->Controls->Add(this->statisticsButton);
		this->actionPanel->Controls->Add(this->exportMenuButton);
		this->actionPanel->Controls->Add(this->checkoutButton);
		this->actionPanel->Controls->Add(this->saveReceiptButton);
		this->actionPanel->Controls->Add(this->historyGroupBox);
		this->historyGroupBox->Controls->Add(this->labelHistory);
		this->historyGroupBox->Controls->Add(this->historyListBox);
		// Добавление панелей и элементов на форму
		this->Controls->Add(this->headerPanel);
		this->Controls->Add(this->menuPanel);
		this->Controls->Add(this->orderPanel);
		this->Controls->Add(this->actionPanel);
		this->Controls->Add(this->customLabel1);
		this->Controls->Add(this->customLabel2);
		this->Controls->Add(this->mainDesignArea);
		this->Controls->Add(this->statusStrip);
		this->MinimumSize = System::Drawing::Size(800, 600);
		this->Name = L"FoodKgzForm";
		this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
		this->Text = L"Food Kgz - Ресторан";
		this->Load += gcnew System::EventHandler(this, &FoodKgzForm::FoodKgzForm_Load_1);
		(cli::safe_cast<System::ComponentModel::ISupportInitialize^>(this->quantityUpDown))->EndInit();
		this->statusStrip->ResumeLayout(false);
		this->statusStrip->PerformLayout();
		this->ResumeLayout(false);
		this->PerformLayout();

	}
#pragma endregion

		// Объявления методов логики (реализация в FoodKgzLogic.cpp)
		void InitializeCustomData();
		void AddMenuItem(System::Int32 id, String^ name, String^ category, System::Double price, String^ description);
		void UpdateMenuDisplay();
		void FilterMenuByCategory();
		void UpdateOrderDisplay();
		FoodKgzData::MenuItem^ GetSelectedMenuItem();

		// Объявления обработчиков событий (реализация в FoodKgzLogic.cpp)
		System::Void categoryComboBox_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void menuListBox_SelectedIndexChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void addButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void removeButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void clearOrderButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void checkoutButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void saveReceiptButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void searchButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void searchTextBox_TextChanged(System::Object^ sender, System::EventArgs^ e);
		System::Void statisticsButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void exportMenuButton_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void customButton1_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void customButton2_Click(System::Object^ sender, System::EventArgs^ e);
		System::Void customPictureBox1_Click(System::Object^ sender, System::EventArgs^ e);

		// Дополнительные функции (реализация в FoodKgzLogic.cpp)
		void SearchInMenu(String^ searchText);
		void ShowOrderStatistics();
		void ExportMenuToFile();
		void UpdateHistoryDisplay();
		System::Double CalculateOrderTotal();
		System::Int32 GetOrderItemCount();

	private:
		System::Void FoodKgzForm_Load(System::Object^ sender, System::EventArgs^ e)
		{
			// Дополнительная инициализация при загрузке формы
		}
	private: System::Void mainMenuStrip_ItemClicked(System::Object^ sender, System::Windows::Forms::ToolStripItemClickedEventArgs^ e) {
		// Обработчик меню - можно добавить логику
	}
private: System::Void FoodKgzForm_Load_1(System::Object^ sender, System::EventArgs^ e) {
}
};
}