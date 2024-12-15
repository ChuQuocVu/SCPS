#pragma once

// CXX Standard Libraries
#include<iostream>
#include<string>
#include<sstream>
#include<cassert>
#include<functional>
#include<random>
#include<thread>
#include<mutex>
#include<chrono>
#include<memory>
#include<algorithm>
#include<limits>
#include<fstream>
#include<math.h>
#include<condition_variable>
#include<regex>
#include<future>

// CXX container
#include<vector>
#include<list>
#include<stack>
#include<queue>
#include<deque>
#include<set>
#include<unordered_set>	
#include<bitset>
#include<map>
#include<unordered_map>
#include<functional>

// Qt framework
#include<QApplication>
#include<QGraphicsEffect>
#include<QGraphicsRotation>
#include<QMatrix4x4>
#include<QDebug>
#include<QMainWindow>
#include<QDir>
#include<QTimer>
#include<QPainter>
#include<QPen>
#include<QFile>
#include<QFrame>
#include<QPushButton>
#include<QTextStream>
#include<QGraphicsBlurEffect>
#include<QRegularExpression>
#include<QVBoxLayout>
#include<QHBoxLayout>
#include<QGridLayout>
#include<QFormLayout>
#include<QFontDatabase>
#include<QLabel>
#include<QStackedWidget>
#include<QScreen>
#include<QObject>
#include<QRegularExpression>
#include<QRegularExpressionMatchIterator>
#include<QRegularExpressionMatch>
#include<QLineEdit>
#include<QPalette>
#include<QColor>
#include<QFontMetrics>
#include<QAbstractListModel>
#include<QListView>
#include<QStyledItemDelegate>
#include<QScrollArea>
#include<QScroller>
#include<QDateTime>

// Qt Events
#include<QEventLoop>
#include<QKeyEvent>
#include<QMouseEvent>

// Qt MultiThreading
#include<QThread>
#include<QMutex>
#include<QMutexLocker>
#include<QSemaphore>

// Qt SQL Server
#include <QSqlQuery>
#include <QtSql/QSqlDatabase>
#include <QSqlError>
#include <QSqlRecord>

//Function libraries
// #include<stdio.h>
// #include<stdarg.h>
// #include<vadefs.h>
// #include<corecrt.h>
// #include<corecrt_wstdio.h>



#if _ON_FRAMEWORK
#if _DYNAMIC_BUILD
#ifdef _MSC_VER
#define SCPS_API __declspec(dllexport)
#else
#define SCPS_API __attribute__((visibility("default")))
#endif
#else
#define SCPS_API
#endif
#else
#if _DYNAMIC_IMPORT
#ifdef _MSC_VER
#define SCPS_API __declspec(dllimport)
#else
#define SCPS_API
#endif
#else
#define SCPS_API
#endif
#endif

// Runtime assert macro
#define SCPS_ASSERT assert

// Static assert macro
#if defined(__clang__) || defined(__gcc__)
#define SCPS_STATIC_ASSERT _Static_assert
#else
#define SCPS_STATIC_ASSERT static_assert
#endif

// Inline macro
#if defined(__clang__) || defined(__gcc__)
#define SCPS_FORCE_INLINE __attribute__((always_inline)) inline
#define SCPS_NOINLINE __attribute__((noinline))
#elif defined(_MSC_VER)
#define SCPS_FORCE_INLINE __forceinline
#define SCPS_NOINLINE __declspec((noinline))
#else
#define SCPS_FORCE_INLINE inline
#define SCPS_NOINLINE
#endif

// Free memory macro
#define SCPS_FREE_MEMORY(memory) if(memory) {delete memory; memory = nullptr;}
#define SCPS_FREE_MEMORY_ARR(arrMemories) \
	for (auto mem : arrMemories) \
	{\
		SCPS_FREE_MEMORY(mem) \
	}

// Bit macro
#define BIT(x) (1 << x)
