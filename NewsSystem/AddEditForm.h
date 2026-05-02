#pragma once
#include "News.h"
#include "NewsDatabase.h"
using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace NewsSystem;

namespace NewsSystem {

    public ref class AddEditForm : public Form {
    private:
        News^ _news;  // nullptr = додавання, інакше = редагування
        NewsDatabase^ _db;

        Label^ lblDate;
        Label^ lblCategory;
        Label^ lblContent;
        Label^ lblSurname;
        Label^ lblName;
        Label^ lblPatronymic;
        DateTimePicker^ dtpDate;
        ComboBox^ cmbCategory;
        TextBox^ txtContent;
        TextBox^ txtSurname;
        TextBox^ txtName;
        TextBox^ txtPatronymic;
        Button^ btnSave;
        Button^ btnCancel;

        void InitializeComponent() {
            // Заголовок залежить від режиму
            this->Text = (_news == nullptr) ? "Додати новину" : "Редагувати новину";
            this->Size = Drawing::Size(460, 440);
            this->FormBorderStyle = System::Windows::Forms::FormBorderStyle::FixedDialog;
            this->MaximizeBox = false;
            this->StartPosition = FormStartPosition::CenterParent;

            // ── Мітки ──────────────────────────────────────────
            array<String^>^ texts = { "Дата:", "Категорія:", "Зміст:",
                                      "Прізвище:", "Ім'я:", "По батькові:" };
            array<int>^ tops = { 20, 60, 100, 210, 250, 290 };

            lblDate = gcnew Label();
            lblCategory = gcnew Label();
            lblContent = gcnew Label();
            lblSurname = gcnew Label();
            lblName = gcnew Label();
            lblPatronymic = gcnew Label();

            array<Label^>^ labels = { lblDate, lblCategory, lblContent,
                                      lblSurname, lblName, lblPatronymic };
            for (int i = 0; i < 6; i++) {
                labels[i]->Text = texts[i];
                labels[i]->Location = Point(20, tops[i]);
                labels[i]->Size = Drawing::Size(110, 24);
                this->Controls->Add(labels[i]);
            }

            // ── Поля вводу ─────────────────────────────────────
            dtpDate = gcnew DateTimePicker();
            dtpDate->Location = Point(140, 16);
            dtpDate->Size = Drawing::Size(290, 24);
            dtpDate->Format = DateTimePickerFormat::Short;

            cmbCategory = gcnew ComboBox();
            cmbCategory->Location = Point(140, 56);
            cmbCategory->Size = Drawing::Size(290, 24);
            cmbCategory->DropDownStyle = ComboBoxStyle::DropDownList;
            cmbCategory->Items->AddRange(gcnew array<Object^>{
                "Політика", "Економіка", "Спорт",
                    "Культура", "Наука", "Суспільство", "Інше"
            });

            txtContent = gcnew TextBox();
            txtContent->Location = Point(140, 96);
            txtContent->Size = Drawing::Size(290, 100);
            txtContent->Multiline = true;
            txtContent->ScrollBars = ScrollBars::Vertical;

            // ── Роздільник «Журналіст» ─────────────────────────
            Label^ sep = gcnew Label();
            sep->Text = "── Журналіст ──────────────────────────────";
            sep->Location = Point(20, 205);
            sep->Size = Drawing::Size(410, 20);
            sep->ForeColor = Color::Gray;
            this->Controls->Add(sep);

            txtSurname = gcnew TextBox();
            txtSurname->Location = Point(140, 206);
            txtSurname->Size = Drawing::Size(290, 24);

            txtName = gcnew TextBox();
            txtName->Location = Point(140, 246);
            txtName->Size = Drawing::Size(290, 24);

            txtPatronymic = gcnew TextBox();
            txtPatronymic->Location = Point(140, 286);
            txtPatronymic->Size = Drawing::Size(290, 24);

            // ── Кнопки ─────────────────────────────────────────
            btnSave = gcnew Button();
            btnSave->Text = "Зберегти";
            btnSave->Location = Point(250, 350);
            btnSave->Size = Drawing::Size(90, 30);
            btnSave->BackColor = Color::FromArgb(40, 120, 80);
            btnSave->ForeColor = Color::White;
            btnSave->FlatStyle = FlatStyle::Flat;
            btnSave->Click += gcnew EventHandler(this, &AddEditForm::btnSave_Click);

            btnCancel = gcnew Button();
            btnCancel->Text = "Скасувати";
            btnCancel->Location = Point(350, 350);
            btnCancel->Size = Drawing::Size(90, 30);
            btnCancel->DialogResult = System::Windows::Forms::DialogResult::Cancel;

            this->Controls->Add(dtpDate);
            this->Controls->Add(cmbCategory);
            this->Controls->Add(txtContent);
            this->Controls->Add(txtSurname);
            this->Controls->Add(txtName);
            this->Controls->Add(txtPatronymic);
            this->Controls->Add(btnSave);
            this->Controls->Add(btnCancel);
            this->CancelButton = btnCancel;
        }

    public:
        AddEditForm(News^ news, NewsDatabase^ db) {
            _news = news;
            _db = db;
            InitializeComponent();

            if (_news != nullptr) {
                // ── Режим редагування: заповнюємо поля ─────────
                dtpDate->Value = _news->Date;
                cmbCategory->Text = _news->Category;
                txtContent->Text = _news->Content;
                txtSurname->Text = _news->Surname;
                txtName->Text = _news->Name;
                txtPatronymic->Text = _news->Patronymic;
            }
            else {
                cmbCategory->SelectedIndex = 0;
            }
        }

        ~AddEditForm() {}

    private:
        void btnSave_Click(Object^ sender, EventArgs^ e) {
            // ── Валідація обов'язкових полів ────────────────────
            if (cmbCategory->SelectedIndex < 0 ||
                String::IsNullOrWhiteSpace(txtContent->Text) ||
                String::IsNullOrWhiteSpace(txtSurname->Text) ||
                String::IsNullOrWhiteSpace(txtName->Text)) {
                MessageBox::Show(
                    "Заповніть всі обов'язкові поля!\n"
                    "(Категорія, Зміст, Прізвище, Ім'я)",
                    "Перевірка даних",
                    MessageBoxButtons::OK,
                    MessageBoxIcon::Warning);
                return;
            }

            if (_news == nullptr) {
                // ── Додавання нової новини ──────────────────────
                News^ n = gcnew News();
                n->Date = dtpDate->Value;
                n->Category = cmbCategory->Text;
                n->Content = txtContent->Text->Trim();
                n->SetJournalistData(
                    txtSurname->Text->Trim(),
                    txtName->Text->Trim(),
                    txtPatronymic->Text->Trim());
                _db->Add(n);
            }
            else {
                // ── Редагування існуючої новини ─────────────────
                _db->EditContent(
                    _news->Id,
                    dtpDate->Value,
                    cmbCategory->Text,
                    txtContent->Text->Trim());
                _db->EditJournalist(
                    _news->Id,
                    txtSurname->Text->Trim(),
                    txtName->Text->Trim(),
                    txtPatronymic->Text->Trim());
            }

            this->DialogResult = System::Windows::Forms::DialogResult::OK;
            this->Close();
        }
    };
}