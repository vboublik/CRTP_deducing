@echo off
rem ===== Колекції учасників патернів: від virtual до впорскування залежностей =====
rem Запуск з Developer Command Prompt (MSVC), з цієї папки:  build.bat
chcp 65001 >nul
cd /d "%~dp0"

for %%F in (1_virtual_collection 2_tuple_lambdas 3_variant_lambdas 4_di_reports) do (
    echo.
    echo === %%F ===
    cl /nologo /std:c++latest /EHsc /utf-8 %%F.cpp /Fe:%%F.exe >nul && %%F.exe
)
echo.
echo --- 1_virtual_collection з /DSHOW_ERRORS (ОЧІКУВАНА ПОМИЛКА):
cl /nologo /std:c++latest /EHsc /utf-8 /DSHOW_ERRORS /Zs 1_virtual_collection.cpp | findstr /i "error"
echo.
echo --- 3_variant_lambdas з /DSHOW_ERRORS (ОЧІКУВАНА ПОМИЛКА):
cl /nologo /std:c++latest /EHsc /utf-8 /DSHOW_ERRORS /Zs 3_variant_lambdas.cpp | findstr /i "error"
del *.obj 2>nul
