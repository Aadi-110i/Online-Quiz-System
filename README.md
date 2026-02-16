# 🎯 Online Quiz System

A modern and professional **Online Quiz Platform** designed for a calm, distraction-free, and user-friendly experience.

Built using **HTML, TailwindCSS, and Vanilla JavaScript**, this quiz system combines elegant UI design with efficient data handling using a **Binary Search Tree (BST)**.

---

## ✨ Features

### 🎨 Professional & Calm UI
- Luxury typography & clean layout
- Soft animations & glassmorphism effects
- Responsive design (mobile + desktop)
- Relaxing color palette for focus

### 🧠 Smart Quiz Engine
- Questions stored using a **Binary Search Tree (BST)**
- Efficient insertion & retrieval
- Smooth question navigation

### ⏱ Timer + Relaxed Mode
- Countdown timer for challenge mode
- Relaxed mode removes time pressure
- Visual progress indicator

### 📊 Live Score Tracker
- Sidebar shows real-time results
- Correct & incorrect indicators
- Final score summary

### 🎯 Accessibility & UX
- Keyboard navigation support
- Focus & hover feedback
- Clear visual answer highlights

---

## 🖥 Preview

Add screenshots here later:

- Start screen  
- Quiz interface  
- Timer mode  
- Score tracker sidebar  

---

## 🏗 Tech Stack

- **HTML5** — structure  
- **TailwindCSS** — styling & responsiveness  
- **JavaScript (Vanilla)** — quiz logic & interactivity  
- **Google Fonts** — typography  
- **Binary Search Tree** — question storage  

---

## 🧩 Data Structure Used

### Binary Search Tree (BST)

The quiz uses a BST to efficiently manage questions.

**Why BST?**
- Fast retrieval using IDs
- Scalable for large question sets
- Ordered traversal support

```js
quiz.insert(id, questionData);
quiz.get(id);
quiz.getInOrder();
