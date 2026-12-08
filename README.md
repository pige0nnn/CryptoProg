# Практическая работа №4: Криптографические библиотеки
**Выполнила:** Архипова А. М. (25ПИ1)

## Структура
* **`hash/`** — хэширование файлов (алгоритм SHA-256).
* **`cipher/`** — шифрование AES-CBC (ключ из пароля).

---

## 1. Программа хэширования (`hash/`)

**Сборка:**
```bash
cd hash
make
```
**Запуск:**
```bash
./hash_prog test.txt
```

## 2. Пример шифрования/расшифрования (cipher/)

**Сборка:**
```bash
cd cipher
make
```
**Зашифрование:**
```bash
./cipher -e test.txt encrypted.bin qwerty
```
**Расшифрование:**
```bash
./cipher -d encrypted.bin decrypted.txt qwerty
```
