import pandas as pd
import matplotlib.pyplot as plt
import os


file_path = "build/simulation_log.csv"
if not os.path.exists(file_path):
    file_path = "simulation_log.csv"

if not os.path.exists(file_path):
    print(f"Ошибка: Файл {file_path} не найден! Запустите симуляцию.")
    exit(1)


print(f"Читаем данные из {file_path}...")
df = pd.read_csv(file_path)


fig, (ax1, ax2) = plt.subplots(2, 1, figsize=(10, 8), sharex=True)

# --- График 1: Температура ---
ax1.plot(df['Time'], df['Temperature'], label='Температура в комнате', color='tab:red', linewidth=2)
ax1.axhline(y=22.0, color='green', linestyle='--', label='Целевая температура (22°C)')
ax1.axhline(y=5.0, color='blue', linestyle=':', label='Уличная температура (5°C)')
ax1.set_ylabel('Температура (°C)')
ax1.set_title('Симуляция работы термостата')
ax1.legend(loc='lower right')
ax1.grid(True, alpha=0.3)


ax2.plot(df['Time'], df['HeaterPower'], label='Нагреватель (0..1)', color='tab:orange')
ax2.plot(df['Time'], df['CoolerPower'], label='Холодильник (0..1)', color='tab:cyan')
ax2.set_xlabel('Время (секунды)')
ax2.set_ylabel('Мощность (доля)')
ax2.set_ylim(-0.05, 1.05)
ax2.legend(loc='upper right')
ax2.grid(True, alpha=0.3)


plt.tight_layout()
plt.savefig('temperature_plot.png', dpi=300) 
print("График сохранен в 'temperature_plot.png'")
plt.show() 