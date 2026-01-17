import pandas as pd
import matplotlib.pyplot as plt

files = [
    "results_sequential.csv",
    "results_openmp.csv", 
    "results_round_robin.csv",
    "results_round_robin_false_sharing.csv",
    "results_local.csv"
]

for file in files:
    try:
        df = pd.read_csv(file)
        print(f"\n=== {file} ===")
        print(df)
        
        plt.figure(figsize=(10, 6))
        plt.plot(df['Threads'], df['Time(ms)'], 'b-', label='Время (мс)')
        plt.plot(df['Threads'], df['Speedup'], 'g-', label='Ускорение')
        plt.plot(df['Threads'], df['Efficiency'], 'r-', label='Эффективность')
        
        plt.xlabel('Количество потоков')
        plt.title(f'Производительность: {file.replace("results_", "").replace(".csv", "")}')
        plt.legend()
        plt.grid(True, alpha=0.3)
        plt.tight_layout()
        plt.show()
        
    except FileNotFoundError:
        print(f"Файл {file} не найден!")
    except Exception as e:
        print(f"Ошибка при обработке {file}: {e}")
