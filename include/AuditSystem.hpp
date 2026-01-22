#pragma once

#include <string>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <thread>
#include <atomic>
#include <iostream>

class AuditSystem {
public:
    AuditSystem() : stopFlag(false) {
        workerThread = std::thread(&AuditSystem::processLogs, this);
    }

    ~AuditSystem() {
        stopFlag = true;
        cv.notify_all();
        if (workerThread.joinable()) {
            workerThread.join();
        }
    }

    // 禁止複製與移動 (Singleton-like behavior or unique resource)
    AuditSystem(const AuditSystem&) = delete;
    AuditSystem& operator=(const AuditSystem&) = delete;

    void log(std::string message) {
        {
            std::lock_guard<std::mutex> lock(queueMutex);
            logQueue.push(std::move(message));
        }
        cv.notify_one();
    }

private:
    void processLogs() {
        while (true) {
            std::string msg;
            {
                std::unique_lock<std::mutex> lock(queueMutex);
                cv.wait(lock, [this] { return stopFlag || !logQueue.empty(); });

                if (stopFlag && logQueue.empty()) {
                    break;
                }

                if (!logQueue.empty()) {
                    msg = std::move(logQueue.front());
                    logQueue.pop();
                }
            }

            if (!msg.empty()) {
                // 模擬寫入日誌 (例如到控制台或檔案)
                std::cout << "[AUDIT] " << msg << std::endl;
            }
        }
    }

    std::queue<std::string> logQueue;
    std::mutex queueMutex;
    std::condition_variable cv;
    std::thread workerThread;
    std::atomic<bool> stopFlag;
};
