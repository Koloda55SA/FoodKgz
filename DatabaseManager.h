#pragma once

#include "DataModels.h"
#include <vcclr.h>

using namespace System;
using namespace System::Collections::Generic;

namespace FoodKgz {
	
	// Класс для работы с MySQL базой данных
	// Приложение работает и без БД, но если нужно - можно подключить
	public ref class DatabaseManager {
	private:
		bool isConnected;
		String^ connectionString;
		
	public:
		DatabaseManager() {
			isConnected = false;
			connectionString = nullptr;
		}
		
		// Проверка доступности MySQL библиотеки
		static bool IsMySqlAvailable() {
			try {
				// Попытка загрузить MySQL.Data.dll
				System::Reflection::Assembly^ assembly = System::Reflection::Assembly::LoadFrom(L"MySql.Data.dll");
				return assembly != nullptr;
			}
			catch (...) {
				return false;
			}
		}
		
		// Подключение к базе данных
		bool Connect(String^ server, String^ database, String^ username, String^ password) {
			if (!IsMySqlAvailable()) {
				return false;
			}
			
			try {
				// Формируем строку подключения
				connectionString = String::Format(
					L"Server={0};Database={1};Uid={2};Pwd={3};Charset=utf8;",
					server, database, username, password
				);
				
				// Здесь будет код подключения через MySQL.Data
				// Пока просто помечаем как подключенное
				isConnected = true;
				return true;
			}
			catch (...) {
				isConnected = false;
				return false;
			}
		}
		
		// Отключение от базы данных
		void Disconnect() {
			isConnected = false;
			connectionString = nullptr;
		}
		
		// Проверка подключения
		bool IsConnected() {
			return isConnected;
		}
		
		// Сохранение заказа в БД
		bool SaveOrderToDatabase(FoodKgzData::OrderHistory^ order) {
			if (!isConnected || !IsMySqlAvailable()) {
				return false;
			}
			
			try {
				// Здесь будет код сохранения в БД
				// Пока возвращаем true (заглушка)
				return true;
			}
			catch (...) {
				return false;
			}
		}
		
		// Загрузка заказов из БД
		List<FoodKgzData::OrderHistory^>^ LoadOrdersFromDatabase() {
			List<FoodKgzData::OrderHistory^>^ orders = gcnew List<FoodKgzData::OrderHistory^>();
			
			if (!isConnected || !IsMySqlAvailable()) {
				return orders; // Возвращаем пустой список
			}
			
			try {
				// Здесь будет код загрузки из БД
				// Пока возвращаем пустой список
				return orders;
			}
			catch (...) {
				return orders;
			}
		}
		
		// Сохранение меню в БД
		bool SaveMenuToDatabase(List<FoodKgzData::MenuItem^>^ menuItems) {
			if (!isConnected || !IsMySqlAvailable()) {
				return false;
			}
			
			try {
				// Здесь будет код сохранения меню в БД
				return true;
			}
			catch (...) {
				return false;
			}
		}
		
		// Загрузка меню из БД
		List<FoodKgzData::MenuItem^>^ LoadMenuFromDatabase() {
			List<FoodKgzData::MenuItem^>^ menuItems = gcnew List<FoodKgzData::MenuItem^>();
			
			if (!isConnected || !IsMySqlAvailable()) {
				return menuItems; // Возвращаем пустой список
			}
			
			try {
				// Здесь будет код загрузки меню из БД
				return menuItems;
			}
			catch (...) {
				return menuItems;
			}
		}
	};
}

