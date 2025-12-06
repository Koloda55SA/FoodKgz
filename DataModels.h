#pragma once

using namespace System;
using namespace System::Collections::Generic;

// Структуры вынесены в отдельный namespace
namespace FoodKgzData {
	public ref struct MenuItem {
		System::Int32 id;
		String^ name;
		String^ category;
		System::Double price;
		String^ description;
	};

	public ref struct OrderItem {
		System::Int32 menuItemId;
		String^ name;
		System::Double price;
		System::Int32 quantity;
		System::Double total;
	};

	public ref struct OrderHistory {
		System::Int32 orderId;
		DateTime^ orderDate;
		List<OrderItem^>^ items;
		System::Double totalAmount;
		String^ receiptText;
	};
}

