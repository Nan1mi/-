#pragma once
#include "Journalist.h"
using namespace System;

namespace NewsSystem {

    // News успадковує Journalist (реалізація вимоги успадкування класів)
    public ref class News : public Journalist {
    private:
        int      _id;
        DateTime _date;
        String^ _category;
        String^ _content;

    public:
        // ── Конструктор за замовчуванням ───────────────────────
        News() : Journalist() {
            _id = 0;
            _date = DateTime::Today;
            _category = String::Empty;
            _content = String::Empty;
        }

        // ── Конструктор з параметрами ──────────────────────────
        News(int id, DateTime date, String^ category, String^ content,
            String^ surname, String^ name, String^ patronymic)
            : Journalist(surname, name, patronymic) {
            _id = id;
            _date = date;
            _category = category;
            _content = content;
        }

        // ── Деструктор ─────────────────────────────────────────
        ~News() {}

        // ── Властивості ────────────────────────────────────────
        property int Id {
            int get() { return _id; }
            void set(int v) { _id = v; }
        }

        property DateTime Date {
            DateTime get() { return _date; }
            void set(DateTime v) { _date = v; }
        }

        property String^ Category {
            String^ get() { return _category; }
            void set(String^ v) { _category = v; }
        }

        property String^ Content {
            String^ get() { return _content; }
            void set(String^ v) { _content = v; }
        }

        // ── Перевизначення віртуального методу GetFullName() ───
        virtual String^ GetFullName() override {
            if (String::IsNullOrWhiteSpace(_surname) &&
                String::IsNullOrWhiteSpace(_name))
                return "(невідомий)";
            return _surname + " " + _name +
                (String::IsNullOrWhiteSpace(_patronymic)
                    ? String::Empty
                    : " " + _patronymic);
        }

        // ── Коротке представлення для звіту ────────────────────
        String^ ToShortString() {
            String^ preview = _content->Length > 40
                ? _content->Substring(0, 40) + "..."
                : _content;
            return String::Format("[{0}] {1} | {2} | {3}",
                _date.ToShortDateString(), _category,
                preview, GetFullName());
        }
    };
}