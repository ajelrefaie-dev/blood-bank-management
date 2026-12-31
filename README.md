# Blood Bank Management System

A C++ console application for donor registration, blood inventory and request validation, accompanied by a local Streamlit operations dashboard.

## C++ application
Compile with a C++11-compatible compiler:

```bash
g++ -std=c++11 -Wall -Wextra -pedantic main.cpp -o blood_bank
./blood_bank
```

## Dashboard
From this folder, install `streamlit` and run `streamlit run dashboard_app.py`. The dashboard provides stock summaries, inventory updates and request checks using local JSON data.

## Scope and safety
The C++ console program and dashboard are independent demonstrations; they do not share a database. Dashboard sample inventory is illustrative. This is not a clinical system and must not be used for real patient care or blood allocation. Do not enter real patient or donor information.

## Stack
C++11, Python, Streamlit, JSON.

## Author
Areej Elrefai — Artificial Intelligence Student
