# SCPS – Smart Car Parking System

**Find a spot. Book it. Pay by QR. Drive in.**
SCPS puts your parking on your phone: register your cars, reserve a space on the live parking map, pay with a QR code and keep every booking and invoice in one place.

![SCPS – splash, home, booking and payment](docs/images/hero.png)

<p align="center">
  <img alt="Qt" src="https://img.shields.io/badge/Qt-Widgets-41CD52?logo=qt&logoColor=white">
  <img alt="C++17" src="https://img.shields.io/badge/C%2B%2B-17-00599C?logo=cplusplus&logoColor=white">
  <img alt="CMake" src="https://img.shields.io/badge/build-CMake-064F8C?logo=cmake&logoColor=white">
  <img alt="Mobile" src="https://img.shields.io/badge/platform-Mobile-6366DD">
  <img alt="SQL Server" src="https://img.shields.io/badge/database-SQL%20Server-CC2927?logo=microsoftsqlserver&logoColor=white">
</p>

---

## System overview

SCPS is the **driver-facing app**. It shares one **SQL Server database** (on a separate machine) with other clients and with the **embedded controllers** at the parking lot that operate barriers and report spot status.

![SCPS is the driver-facing app; a database server and embedded controllers at the parking lot complete the system.](docs/images/system-overview.png)

---

## Table of contents

1. [Highlights](#highlights)
2. [Use cases](#use-cases)
   - [1. Create an account](#1-create-an-account)
   - [2. Sign in and verify with OTP](#2-sign-in-and-verify-with-otp)
   - [3. Recover a forgotten password](#3-recover-a-forgotten-password)
   - [4. Register your cars](#4-register-your-cars)
   - [5. Edit or remove a car](#5-edit-or-remove-a-car)
   - [6. Book a spot and pay](#6-book-a-spot-and-pay)
   - [7. Track bookings, invoices and notifications](#7-track-bookings-invoices-and-notifications)
   - [8. Manage your account](#8-manage-your-account)
3. [Feature summary](#feature-summary)
4. [Getting started](#getting-started)
5. [Engineering notes](#engineering-notes)
6. [Links](#links)

---

## Highlights

| | |
|---|---|
| **Book in a few taps** | Choose your car, pick a spot on the parking map, confirm and pay. |
| **Pay by QR** | A QR code and a ready-made transfer note (your license plate) make payment quick. |
| **Secure access** | Phone-number sign-up and sign-in, SMS one-time passwords with countdown and resend. |
| **Your cars, your list** | Add, edit and remove vehicles; each card shows plate, brand and approval status. |
| **Everything in one place** | My Booking, Invoice and Notifications are one tap from Home. |
| **Helpful feedback** | Every form tells you exactly what is wrong: empty fields, mismatched passwords, unknown phone number, expired or invalid OTP, duplicate plate. |
| **Runs on your phone** | Deployed to mobile, built with Qt and C++. |

---

## Use cases

> All screens below are taken from the product's Figma design.
> [Open the design on Figma](https://www.figma.com/design/YoM0K5aQQnwbnVH0h6qXTn/SCPS?node-id=0-1&p=f)

### 1. Create an account

**Goal:** get started with just a phone number.

A splash screen leads to **Create your account**. Enter phone number, password, confirmation and full name, then tap **Sign Up**.

![Splash, sign up, filled form, validation error](docs/images/01-sign-up.png)

| Screen | What happens |
|---|---|
| Splash | SCPS logo and name, then the sign-up flow. |
| Empty form | Clear labels, password fields with a show/hide toggle. |
| Filled form | Ready to submit. |
| Validation | Missing information or mismatched passwords are highlighted in red with a clear message. |

---

### 2. Sign in and verify with OTP

**Goal:** sign in quickly and prove it is really you.

Sign in with phone number and password. A wrong combination is flagged right away. Verification uses a four-digit code sent by SMS, shown with a **29-second resend countdown**.

![Sign in, login error, OTP entry, invalid OTP, expired OTP](docs/images/02-sign-in-otp.png)

- **Sign in:** phone number, password, *Forgot password*, link to sign up.
- **Login error:** "Your account or password is incorrect, please check again."
- **OTP entry:** four boxes, numeric keypad, **Resend** with countdown.
- **Invalid OTP:** "Invalid OTP code. Please enter again."
- **Expired OTP:** "OTP code has expired. Please click resend OTP", with **Resend** and **Exit**.

---

### 3. Recover a forgotten password

**Goal:** get back in without contacting support.

1. Tap **Forgot password** and enter your phone number.
2. Unknown or empty numbers are rejected with a friendly message.
3. Verify with the SMS OTP.
4. Set and confirm a new password. A mismatch is called out, and success returns you to login.

![Forgot password: phone number, errors, new password, success](docs/images/03-password-recovery.png)

---

### 4. Register your cars

**Goal:** keep your vehicles ready for booking.

Home gives three big shortcuts: **My Car**, **My Booking** and **Invoice**. In **My Car**, add a vehicle with its license plate and brand. Each plate can only be registered once, and a duplicate is rejected with a clear message.

![Home, My Car, add car, duplicate plate, car list](docs/images/04-cars-add.png)

Each car card shows plate, brand or seat count, approval status, and shortcuts to **Booking**, **Edit** and **Remove**.

---

### 5. Edit or remove a car

**Goal:** keep your list accurate.

- **Edit** a car's details and get an "Information changed successfully" confirmation.
- **Remove** asks first: "Are you sure you want to remove this car from your car list?" with **Yes** and **No**.

![Edit car, saved, confirm removal, updated list](docs/images/05-cars-edit-remove.png)

---

### 6. Book a spot and pay

**Goal:** reserve a space and pay in one flow.

1. Tap **Booking** on one of your cars.
2. The parking map shows spots **A1, A2, A3** with colour status, plus the **Entry** and **Exit** barriers.
3. Pick a spot. The confirmation card shows your plate, parking spot, period of time and amount.
4. Continue to payment: scan the **QR code** for the amount, with the transfer note filled in with your license plate, then tap **Pay**.
5. A notification confirms that the payment succeeded.

![Parking map, confirm booking, QR payment, notification](docs/images/06-book-pay.png)

---

### 7. Track bookings, invoices and notifications

**Goal:** see what you booked, what you paid and what needs attention.

- **My Booking** lists every reservation with plate, date, parking spot, expiry time and status, plus **Open** and **Close** controls.
- **Invoice** lists each invoice with ID, booking ID, start and end date, amount (VND), time charged and payment status.
- **Notifications** tell you when a booking has expired or a payment went through.

![My Booking, Invoice, Notifications](docs/images/07-bookings-invoices.png)

---

### 8. Manage your account

**Goal:** keep your profile and security under control.

The **Profile** tab shows your name and leads to **Account**, **Support & Help** and **Log Out**. Under **Account**, open **Personal Information** to change your name or phone number, change your password with confirmation and error feedback, or delete the account.

![Profile, account options, personal information, edit name, edit phone](docs/images/08-account.png)

Change password checks that the new password and its confirmation match, and confirms when the change is done.

![Edit password: mismatch and success](docs/images/09-change-password.png)

---

## Feature summary

**Account and security**
- Sign up, sign in, log out
- SMS OTP with countdown, resend, invalid and expired states
- Forgot and reset password
- Change password, name and phone number
- Delete account

**Vehicles**
- Add, edit and remove cars
- Duplicate license plate protection
- Approval status on every car

**Booking and payment**
- Parking map with spots and entry and exit barriers
- Booking confirmation with spot, period and amount
- QR code payment with license plate as transfer note

**History and support**
- My Booking with Open and Close
- Invoices with payment status
- In-app notifications
- Support & Help screen

---

## Getting started

**Requirements:** Qt 5.15 or Qt 6 (Widgets, Sql), CMake 3.16 or newer, a C++17 compiler, and access to a SQL Server instance.

```bash
git clone https://github.com/ChuQuocVu/SCPS.git
cd SCPS
cmake -S . -B build
cmake --build build --config Release
```

Configure the database connection before the first run, then launch the `SCPS` executable.

---

## Engineering notes

For readers who want to look under the hood.

- **Four layers, four CMake libraries:** `Core` (controller, scenes, events, threads, timers), `Service` (search, booking, scene services), `View` (widgets and styling) and `CoS` (database access).
- **Scene-based navigation:** every screen is a scene, and moving between screens is handled by a scene manager.
- **Data layer:** QtSql with SQL Server, one class per table (accounts, vehicles, bookings, OTP requests, barriers, parking spots, invoices).
- **Payment record:** invoices store the QR code URL, VNPay transaction ID and payment status.
- **Styling outside the code:** widget styles live in QSS files.
- **Build:** CMake, C++17, Qt 5 and Qt 6, MSVC and other compilers.

**Tech stack:** C++17 · Qt Widgets · QtSql · QSS · CMake · spdlog · SQL Server · Figma

---

## Links

- Source code: https://github.com/ChuQuocVu/SCPS
- UI design: https://www.figma.com/design/YoM0K5aQQnwbnVH0h6qXTn/SCPS?node-id=0-1&p=f
