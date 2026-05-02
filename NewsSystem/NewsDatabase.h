#pragma once
#include "News.h"
#using <System.Data.dll>
#using <System.Windows.Forms.dll>

using namespace System;
using namespace System::Data;
using namespace System::Data::OleDb;
using namespace System::Collections::Generic;
using namespace System::Windows::Forms;
using namespace System::IO;

namespace NewsSystem {

    public ref class NewsDatabase {
    private:
        String^ _connStr;

        OleDbConnection^ GetConn() {
            return gcnew OleDbConnection(_connStr);
        }

    public:
        NewsDatabase() {
            String^ appDir = Path::GetDirectoryName(System::Reflection::Assembly::GetExecutingAssembly()->Location);
            String^ dbPath = Path::Combine(appDir, L"NewsDB.accdb");

            if (!File::Exists(dbPath)) {
                MessageBox::Show(L"Файл бази даних не знайдено: " + dbPath + L". Скопіюйте NewsDB.accdb до папки з .exe файлом.", L"Увага", MessageBoxButtons::OK, MessageBoxIcon::Warning);
            }

            _connStr = L"Provider=Microsoft.ACE.OLEDB.12.0;Data Source=" + dbPath + L";";
        }

        ~NewsDatabase() {}

        List<News^>^ LoadAll() {
            List<News^>^ list = gcnew List<News^>();
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(L"SELECT * FROM [Новини] ORDER BY [Дата] DESC", conn);
                OleDbDataReader^ r = cmd->ExecuteReader();
                while (r->Read()) {
                    list->Add(gcnew News(r->GetInt32(0), r->GetDateTime(1), r->GetString(2), r->GetString(3), r->GetString(4), r->GetString(5), r->GetString(6)));
                }
                r->Close();
            }
            catch (Exception^ ex) {
                MessageBox::Show(L"Помилка завантаження: " + ex->Message, L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
            return list;
        }

        void Add(News^ n) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(L"INSERT INTO [Новини] ([Дата], [Категорія], [Зміст], [Прізвище], [Імя], [ПоБатькові]) VALUES (@d, @cat, @cont, @sur, @nm, @pat)", conn);

                cmd->Parameters->AddWithValue(L"@d", n->Date);
                cmd->Parameters->AddWithValue(L"@cat", n->Category);
                cmd->Parameters->AddWithValue(L"@cont", n->Content);
                cmd->Parameters->AddWithValue(L"@sur", n->Surname);
                cmd->Parameters->AddWithValue(L"@nm", n->Name);
                cmd->Parameters->AddWithValue(L"@pat", n->Patronymic);
                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show(L"Помилка додавання: " + ex->Message, L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        void Delete(int id) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(L"DELETE FROM [Новини] WHERE ID=@id", conn);
                cmd->Parameters->AddWithValue(L"@id", id);
                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show(L"Помилка видалення: " + ex->Message, L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        void EditContent(int id, DateTime date, String^ cat, String^ content) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(L"UPDATE [Новини] SET [Дата]=@d, [Категорія]=@cat, [Зміст]=@cont WHERE ID=@id", conn);
                cmd->Parameters->AddWithValue(L"@d", date);
                cmd->Parameters->AddWithValue(L"@cat", cat);
                cmd->Parameters->AddWithValue(L"@cont", content);
                cmd->Parameters->AddWithValue(L"@id", id);
                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show(L"Помилка редагування: " + ex->Message, L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        void EditJournalist(int id, String^ surname, String^ name, String^ patronymic) {
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(L"UPDATE [Новини] SET [Прізвище]=@sur, [Імя]=@nm, [ПоБатькові]=@pat WHERE ID=@id", conn);
                cmd->Parameters->AddWithValue(L"@sur", surname);
                cmd->Parameters->AddWithValue(L"@nm", name);
                cmd->Parameters->AddWithValue(L"@pat", patronymic);
                cmd->Parameters->AddWithValue(L"@id", id);
                cmd->ExecuteNonQuery();
            }
            catch (Exception^ ex) {
                MessageBox::Show(L"Помилка: " + ex->Message, L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
        }

        List<News^>^ GetByPeriod(DateTime from, DateTime to) {
            List<News^>^ list = gcnew List<News^>();
            OleDbConnection^ conn = GetConn();
            try {
                conn->Open();
                OleDbCommand^ cmd = gcnew OleDbCommand(L"SELECT * FROM [Новини] WHERE [Дата] >= @f AND [Дата] <= @t ORDER BY [Дата] DESC", conn);

                OleDbParameter^ pFrom = gcnew OleDbParameter(L"@f", OleDbType::Date);
                pFrom->Value = from.Date;
                cmd->Parameters->Add(pFrom);

                OleDbParameter^ pTo = gcnew OleDbParameter(L"@t", OleDbType::Date);
                pTo->Value = to.Date.AddDays(1).AddSeconds(-1);
                cmd->Parameters->Add(pTo);

                OleDbDataReader^ r = cmd->ExecuteReader();
                while (r->Read()) {
                    list->Add(gcnew News(r->GetInt32(0), r->GetDateTime(1), r->GetString(2), r->GetString(3), r->GetString(4), r->GetString(5), r->GetString(6)));
                }
                r->Close();
            }
            catch (Exception^ ex) {
                MessageBox::Show(L"Помилка фільтрації: " + ex->Message, L"Помилка", MessageBoxButtons::OK, MessageBoxIcon::Error);
            }
            finally { conn->Close(); }
            return list;
        }

        Dictionary<String^, int>^ GetStatsByCategory(DateTime from, DateTime to) {
            Dictionary<String^, int>^ result = gcnew Dictionary<String^, int>();
            for each (News ^ n in GetByPeriod(from, to)) {
                if (!result->ContainsKey(n->Category))
                    result[n->Category] = 0;
                result[n->Category]++;
            }
            return result;
        }

        Dictionary<String^, int>^ GetStatsByJournalist(DateTime from, DateTime to) {
            Dictionary<String^, int>^ result = gcnew Dictionary<String^, int>();
            for each (News ^ n in GetByPeriod(from, to)) {
                String^ fio = n->GetFullName();
                if (!result->ContainsKey(fio))
                    result[fio] = 0;
                result[fio]++;
            }
            return result;
        }
    };
}