# News Redundancy & Information Overload Analyzer

A Data Structures and Algorithms college project.

## Architecture
- **Backend**: Pure C (all DSA, algorithms, analysis)
- **Frontend**: Python + Streamlit (display only)
- **Communication**: JSON via subprocess

## Status
🚧 Under Construction — Phase 1 complete.

## How to Run

### Backend (C)
```bash
cd NewsAnalyzer/backend
C:\MinGW\bin\gcc.exe -Wall -g -std=c99 -o news_analyzer.exe main.c
.\news_analyzer.exe
```

### Frontend (Streamlit) — Available in Phase 15
```bash
pip install -r requirements.txt
streamlit run gui/app.py
```
