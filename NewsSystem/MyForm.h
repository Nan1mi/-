#pragma once
#include "News.h"
#include "NewsDatabase.h"
#include "AddEditForm.h"
#include "ReportForm.h"

using namespace System;
using namespace System::Windows::Forms;
using namespace System::Drawing;
using namespace System::Collections::Generic;

namespace NewsSystem {

    public ref class MainForm : public Form {
    private:
        NewsDatabase^ _db;
        List<News^>^ _newsList;

        System::Windows::Forms::DataGridView^ dgv;
        System::Windows::Forms::Button^ btnAdd;
        System::Windows::Forms::Button^ btnEdit;
        System::Windows::Forms::Button^ btnDelete;
        System::Windows::Forms::Button^ btnFilter;
        System::Windows::Forms::Button^ btnReset;
        System::Windows::Forms::Button^ btnReport;
        System::Windows::Forms::DateTimePicker^ dtpFrom;
        System::Windows::Forms::DateTimePicker^ dtpTo;
        System::Windows::Forms::Label^ lblFrom;
        System::Windows::Forms::Label^ lblTo;
        System::Windows::Forms::Label^ lblTitle;
        System::Windows::Forms::Label^ lblCount;
        System::Windows::Forms::Panel^ filterPanel;

        void InitializeComponent(void) {
            System::Windows::Forms::DataGridViewCellStyle^ dataGridViewCellStyle1 =
                (gcnew System::Windows::Forms::DataGridViewCellStyle());
            this->lblTitle = (gcnew System::Windows::Forms::Label());
            this->lblFrom = (gcnew System::Windows::Forms::Label());
            this->dtpFrom = (gcnew System::Windows::Forms::DateTimePicker());
            this->lblTo = (gcnew System::Windows::Forms::Label());
            this->dtpTo = (gcnew System::Windows::Forms::DateTimePicker());
            this->btnFilter = (gcnew System::Windows::Forms::Button());
            this->btnReset = (gcnew System::Windows::Forms::Button());
            this->btnAdd = (gcnew System::Windows::Forms::Button());
            this->btnEdit = (gcnew System::Windows::Forms::Button());
            this->btnDelete = (gcnew System::Windows::Forms::Button());
            this->dgv = (gcnew System::Windows::Forms::DataGridView());
            this->lblCount = (gcnew System::Windows::Forms::Label());
            this->btnReport = (gcnew System::Windows::Forms::Button());
            this->filterPanel = (gcnew System::Windows::Forms::Panel());

            // Виправлено кастинг, щоб парсер Visual Studio не ламався
            ((System::ComponentModel::ISupportInitialize^)(this->dgv))->BeginInit();

            this->filterPanel->SuspendLayout();
            this->SuspendLayout();
            // lblTitle
            this->lblTitle->Font = (gcnew System::Drawing::Font(
                L"Segoe UI", 15, System::Drawing::FontStyle::Bold));
            this->lblTitle->ForeColor = System::Drawing::Color::FromArgb(30, 80, 160);
            this->lblTitle->Location = System::Drawing::Point(20, 9);
            this->lblTitle->Name = L"lblTitle";
            this->lblTitle->Size = System::Drawing::Size(300, 34);
            this->lblTitle->TabIndex = 0;
            this->lblTitle->Text = L"\u0420\u0435\u0454\u0441\u0442\u0440 \u043d\u043e\u0432\u0438\u043d";
            // lblFrom
            this->lblFrom->Location = System::Drawing::Point(15, 17);
            this->lblFrom->Name = L"lblFrom";
            this->lblFrom->Size = System::Drawing::Size(25, 24);
            this->lblFrom->TabIndex = 0;
            this->lblFrom->Text = L"\u0417:";
            // dtpFrom
            this->dtpFrom->Format = System::Windows::Forms::DateTimePickerFormat::Short;
            this->dtpFrom->Location = System::Drawing::Point(42, 14);
            this->dtpFrom->Name = L"dtpFrom";
            this->dtpFrom->Size = System::Drawing::Size(160, 20);
            this->dtpFrom->TabIndex = 1;
            // lblTo
            this->lblTo->Location = System::Drawing::Point(215, 17);
            this->lblTo->Name = L"lblTo";
            this->lblTo->Size = System::Drawing::Size(30, 24);
            this->lblTo->TabIndex = 2;
            this->lblTo->Text = L"\u0414\u043e:";
            // dtpTo
            this->dtpTo->Format = System::Windows::Forms::DateTimePickerFormat::Short;
            this->dtpTo->Location = System::Drawing::Point(250, 13);
            this->dtpTo->Name = L"dtpTo";
            this->dtpTo->Size = System::Drawing::Size(160, 20);
            this->dtpTo->TabIndex = 3;
            // btnFilter
            this->btnFilter->BackColor = System::Drawing::Color::FromArgb(30, 80, 160);
            this->btnFilter->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnFilter->ForeColor = System::Drawing::Color::White;
            this->btnFilter->Location = System::Drawing::Point(425, 7);
            this->btnFilter->Name = L"btnFilter";
            this->btnFilter->Size = System::Drawing::Size(95, 28);
            this->btnFilter->TabIndex = 4;
            this->btnFilter->Text = L"\u0424\u0456\u043b\u044c\u0442\u0440";
            this->btnFilter->UseVisualStyleBackColor = false;
            this->btnFilter->Click += gcnew System::EventHandler(this, &MainForm::btnFilter_Click);
            // btnReset
            this->btnReset->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnReset->Location = System::Drawing::Point(526, 7);
            this->btnReset->Name = L"btnReset";
            this->btnReset->Size = System::Drawing::Size(95, 28);
            this->btnReset->TabIndex = 5;
            this->btnReset->Text = L"\u0421\u043a\u0438\u043d\u0443\u0442\u0438";
            this->btnReset->Click += gcnew System::EventHandler(this, &MainForm::btnReset_Click);
            // btnAdd
            this->btnAdd->BackColor = System::Drawing::Color::FromArgb(40, 120, 70);
            this->btnAdd->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnAdd->ForeColor = System::Drawing::Color::White;
            this->btnAdd->Location = System::Drawing::Point(635, 8);
            this->btnAdd->Name = L"btnAdd";
            this->btnAdd->Size = System::Drawing::Size(90, 28);
            this->btnAdd->TabIndex = 6;
            this->btnAdd->Text = L"+ \u0414\u043e\u0434\u0430\u0442\u0438";
            this->btnAdd->UseVisualStyleBackColor = false;
            this->btnAdd->Click += gcnew System::EventHandler(this, &MainForm::btnAdd_Click);
            // btnEdit
            this->btnEdit->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnEdit->Location = System::Drawing::Point(730, 8);
            this->btnEdit->Name = L"btnEdit";
            this->btnEdit->Size = System::Drawing::Size(100, 28);
            this->btnEdit->TabIndex = 7;
            this->btnEdit->Text = L"\u0420\u0435\u0434\u0430\u0433\u0443\u0432\u0430\u0442\u0438";
            this->btnEdit->Click += gcnew System::EventHandler(this, &MainForm::btnEdit_Click);
            // btnDelete
            this->btnDelete->BackColor = System::Drawing::Color::FromArgb(180, 50, 50);
            this->btnDelete->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnDelete->ForeColor = System::Drawing::Color::White;
            this->btnDelete->Location = System::Drawing::Point(836, 8);
            this->btnDelete->Name = L"btnDelete";
            this->btnDelete->Size = System::Drawing::Size(100, 28);
            this->btnDelete->TabIndex = 8;
            this->btnDelete->Text = L"\u0412\u0438\u0434\u0430\u043b\u0438\u0442\u0438";
            this->btnDelete->UseVisualStyleBackColor = false;
            this->btnDelete->Click += gcnew System::EventHandler(this, &MainForm::btnDelete_Click);
            // dgv
            this->dgv->AllowUserToAddRows = false;
            this->dgv->AllowUserToDeleteRows = false;
            this->dgv->AutoSizeColumnsMode =
                System::Windows::Forms::DataGridViewAutoSizeColumnsMode::Fill;
            this->dgv->BackgroundColor = System::Drawing::Color::White;
            this->dgv->BorderStyle = System::Windows::Forms::BorderStyle::None;
            dataGridViewCellStyle1->BackColor = System::Drawing::Color::FromArgb(30, 80, 160);
            dataGridViewCellStyle1->ForeColor = System::Drawing::Color::White;
            dataGridViewCellStyle1->WrapMode =
                System::Windows::Forms::DataGridViewTriState::True;
            this->dgv->ColumnHeadersDefaultCellStyle = dataGridViewCellStyle1;
            this->dgv->ColumnHeadersHeight = 30;
            this->dgv->Location = System::Drawing::Point(20, 100);
            this->dgv->Name = L"dgv";
            this->dgv->ReadOnly = true;
            this->dgv->RowHeadersVisible = false;
            this->dgv->SelectionMode =
                System::Windows::Forms::DataGridViewSelectionMode::FullRowSelect;
            this->dgv->MultiSelect = false;
            this->dgv->Size = System::Drawing::Size(905, 430);
            this->dgv->TabIndex = 2;
            this->dgv->AlternatingRowsDefaultCellStyle->BackColor =
                System::Drawing::Color::FromArgb(245, 248, 255);
            // lblCount
            this->lblCount->ForeColor = System::Drawing::Color::Gray;
            this->lblCount->Location = System::Drawing::Point(200, 545);
            this->lblCount->Name = L"lblCount";
            this->lblCount->Size = System::Drawing::Size(300, 22);
            this->lblCount->TabIndex = 4;
            // btnReport
            this->btnReport->BackColor = System::Drawing::Color::FromArgb(90, 60, 130);
            this->btnReport->FlatStyle = System::Windows::Forms::FlatStyle::Flat;
            this->btnReport->ForeColor = System::Drawing::Color::White;
            this->btnReport->Location = System::Drawing::Point(20, 540);
            this->btnReport->Name = L"btnReport";
            this->btnReport->Size = System::Drawing::Size(170, 30);
            this->btnReport->TabIndex = 3;
            this->btnReport->Text = L"\u0421\u0444\u043e\u0440\u043c\u0443\u0432\u0430\u0442\u0438 \u0437\u0432\u0456\u0442";
            this->btnReport->UseVisualStyleBackColor = false;
            this->btnReport->Click += gcnew System::EventHandler(this, &MainForm::btnReport_Click);
            // filterPanel
            this->filterPanel->BackColor = System::Drawing::Color::FromArgb(240, 244, 255);
            this->filterPanel->Controls->Add(this->lblFrom);
            this->filterPanel->Controls->Add(this->dtpFrom);
            this->filterPanel->Controls->Add(this->lblTo);
            this->filterPanel->Controls->Add(this->dtpTo);
            this->filterPanel->Controls->Add(this->btnFilter);
            this->filterPanel->Controls->Add(this->btnReset);
            this->filterPanel->Controls->Add(this->btnAdd);
            this->filterPanel->Controls->Add(this->btnEdit);
            this->filterPanel->Controls->Add(this->btnDelete);
            this->filterPanel->Location = System::Drawing::Point(0, 50);
            this->filterPanel->Name = L"filterPanel";
            this->filterPanel->Size = System::Drawing::Size(950, 44);
            this->filterPanel->TabIndex = 1;
            // MainForm
            this->ClientSize = System::Drawing::Size(951, 580);
            this->MinimumSize = System::Drawing::Size(800, 500);
            this->Controls->Add(this->lblTitle);
            this->Controls->Add(this->filterPanel);
            this->Controls->Add(this->dgv);
            this->Controls->Add(this->btnReport);
            this->Controls->Add(this->lblCount);
            this->Name = L"MainForm";
            this->StartPosition = System::Windows::Forms::FormStartPosition::CenterScreen;
            this->Text = L"\u0421\u0438\u0441\u0442\u0435\u043c\u0430 \u0440\u0435\u0454\u0441\u0442\u0440\u0430\u0446\u0456\u0457 \u043d\u043e\u0432\u0438\u043d";
            this->Load += gcnew System::EventHandler(this, &MainForm::MainForm_Load);

            // Знову виправлено кастинг
            ((System::ComponentModel::ISupportInitialize^)(this->dgv))->EndInit();

            this->filterPanel->ResumeLayout(false);
            this->ResumeLayout(false);
        }

    public:
        MainForm() {
            _db = gcnew NewsDatabase();
            InitializeComponent();
            // AnchorStyles з | оператором - тільки поза InitializeComponent
            this->filterPanel->Anchor = AnchorStyles::Top | AnchorStyles::Left | AnchorStyles::Right;
            this->dgv->Anchor = AnchorStyles::Top | AnchorStyles::Bottom | AnchorStyles::Left | AnchorStyles::Right;
            this->lblCount->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            this->btnReport->Anchor = AnchorStyles::Bottom | AnchorStyles::Left;
            dtpFrom->Value = DateTime::Today.AddMonths(-1);
            dtpTo->Value = DateTime::Today;
            AddColumn(L"ID", L"ID", 5);
            AddColumn(L"Date", L" Дата", 10);
            AddColumn(L"Category", L"Категоріч", 14);
            AddColumn(L"Content", L"Зміст", 46);
            AddColumn(L"Journalist", L"Журналіст", 25);
        }

        ~MainForm() {}

    private:
        void AddColumn(String^ name, String^ header, int w) {
            DataGridViewTextBoxColumn^ col = gcnew DataGridViewTextBoxColumn();
            col->Name = name;
            col->HeaderText = header;
            col->FillWeight = (float)w;
            dgv->Columns->Add(col);
        }

        void MainForm_Load(Object^ sender, EventArgs^ e) {
            LoadGrid(_db->LoadAll());
        }

        void LoadGrid(List<News^>^ list) {
            _newsList = list;
            dgv->Rows->Clear();
            for each (News ^ n in list) {
                String^ preview = n->Content->Length > 70
                    ? n->Content->Substring(0, 70) + L"..."
                    : n->Content;
                dgv->Rows->Add(
                    n->Id,
                    n->Date.ToString(L"dd.MM.yyyy"),
                    n->Category,
                    preview,
                    n->GetFullName());
            }
            lblCount->Text = L"\u0417\u0430\u043f\u0438\u0441\u0456\u0432: " + list->Count.ToString();
        }

        News^ GetSelectedNews() {
            if (dgv->SelectedRows->Count == 0) return nullptr;
            int id = Convert::ToInt32(dgv->SelectedRows[0]->Cells[L"ID"]->Value);
            for each (News ^ n in _newsList)
                if (n->Id == id) return n;
            return nullptr;
        }

        void btnAdd_Click(Object^ sender, EventArgs^ e) {
            AddEditForm^ f = gcnew AddEditForm(nullptr, _db);
            if (f->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
                LoadGrid(_db->LoadAll());
        }

        void btnEdit_Click(Object^ sender, EventArgs^ e) {
            News^ n = GetSelectedNews();
            if (n == nullptr) {
                MessageBox::Show(L"\u041e\u0431\u0435\u0440\u0456\u0442\u044c \u043d\u043e\u0432\u0438\u043d\u0443 \u0434\u043b\u044f \u0440\u0435\u0434\u0430\u0433\u0443\u0432\u0430\u043d\u043d\u044f.",
                    L"\u0423\u0432\u0430\u0433\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            AddEditForm^ f = gcnew AddEditForm(n, _db);
            if (f->ShowDialog(this) == System::Windows::Forms::DialogResult::OK)
                LoadGrid(_db->LoadAll());
        }

        void btnDelete_Click(Object^ sender, EventArgs^ e) {
            News^ n = GetSelectedNews();
            if (n == nullptr) {
                MessageBox::Show(L"\u041e\u0431\u0435\u0440\u0456\u0442\u044c \u043d\u043e\u0432\u0438\u043d\u0443 \u0434\u043b\u044f \u0432\u0438\u0434\u0430\u043b\u0435\u043d\u043d\u044f.",
                    L"\u0423\u0432\u0430\u0433\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            String^ msg = L"\u0412\u0438\u0434\u0430\u043b\u0438\u0442\u0438 \u043d\u043e\u0432\u0438\u043d\u0443 '" +
                n->Category + L" | " + n->Date.ToString(L"dd.MM.yyyy") + L"'?";
            if (MessageBox::Show(msg, L"\u041f\u0456\u0434\u0442\u0432\u0435\u0440\u0434\u0436\u0435\u043d\u043d\u044f",
                MessageBoxButtons::YesNo, MessageBoxIcon::Question) ==
                System::Windows::Forms::DialogResult::Yes) {
                _db->Delete(n->Id);
                LoadGrid(_db->LoadAll());
            }
        }

        void btnFilter_Click(Object^ sender, EventArgs^ e) {
            if (dtpFrom->Value.Date > dtpTo->Value.Date) {
                MessageBox::Show(L"\u0414\u0430\u0442\u0430 '\u0417' \u043d\u0435 \u043c\u043e\u0436\u0435 \u0431\u0443\u0442\u0438 \u043f\u0456\u0437\u043d\u0456\u0448\u0435 \u0434\u0430\u0442\u0438 '\u0414\u043e'!",
                    L"\u041f\u0435\u0440\u0435\u0432\u0456\u0440\u043a\u0430", MessageBoxButtons::OK, MessageBoxIcon::Warning);
                return;
            }
            LoadGrid(_db->GetByPeriod(dtpFrom->Value.Date, dtpTo->Value.Date));
        }

        void btnReset_Click(Object^ sender, EventArgs^ e) {
            dtpFrom->Value = DateTime::Today.AddMonths(-1);
            dtpTo->Value = DateTime::Today;
            LoadGrid(_db->LoadAll());
        }

        void btnReport_Click(Object^ sender, EventArgs^ e) {
            ReportForm^ f = gcnew ReportForm(_db);
            f->ShowDialog(this);
        }
    };
}