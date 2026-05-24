import pandas as pd
import matplotlib.pyplot as plt
import os

file_path = 'sort_results.csv'
datasets = {}
current_dataset = None
current_data = []
headers = []

if not os.path.exists(file_path):
    print(f"Ошибка: файл {file_path} не найден!")
    exit(1)

with open(file_path, 'r', encoding='utf-8') as f:
    for line in f:
        line = line.strip()
        if not line:
            continue
        if line.startswith('=== ТИП МАССИВА:'):
            current_dataset = line.replace('=== ТИП МАССИВА: ', '').replace(' ===', '')
            current_data = []
            datasets[current_dataset] = current_data
        elif line.startswith('Size'):
            headers = line.split(',')
        else:
            current_data.append(line.split(','))

label_map = {
    'StdQS': 'std::sort (QuickSort)',
    'StdMS': 'std::stable_sort (MergeSort)',
    'StrMS': 'String MergeSort (A1m)',
    'StrQS': 'String QuickSort (A1q)',
    'Radix': 'MSD Radix Sort (A1r)',
    'RadixSwitch': 'MSD Radix + StrQS (A1rq)'
}

# Строим графики для каждого типа массива
for ds_name, data in datasets.items():
    if not data:
        continue

    df = pd.DataFrame(data, columns=headers)
    df = df.apply(pd.to_numeric)

    plt.figure(figsize=(12, 7))
    time_cols = [col for col in headers if 'Time' in col]
    for col in time_cols:
        alg = col.replace('_Time', '')
        plt.plot(df['Size'], df[col], label=label_map.get(alg, alg), marker='o', markersize=4, linewidth=2)

    plt.title(f'{ds_name}: Время выполнения', fontsize=14, pad=15)
    plt.xlabel('Размер массива (n)', fontsize=12)
    plt.ylabel('Время (микросекунды)', fontsize=12)
    plt.legend(fontsize=10)
    plt.grid(True, linestyle='--', alpha=0.7)
    plt.tight_layout()
    plt.savefig(f'{ds_name}_Time.png', dpi=300)
    plt.close()

    plt.figure(figsize=(12, 7))
    comp_cols = [col for col in headers if 'Comp' in col]
    for col in comp_cols:
        alg = col.replace('_Comp', '')
        plt.plot(df['Size'], df[col], label=label_map.get(alg, alg), marker='o', markersize=4, linewidth=2)

    plt.title(f'{ds_name}: Количество посимвольных сравнений', fontsize=14, pad=15)
    plt.xlabel('Размер массива (n)', fontsize=12)
    plt.ylabel('Количество сравнений', fontsize=12)
    plt.legend(fontsize=10)
    plt.grid(True, linestyle='--', alpha=0.7)
    plt.tight_layout()
    plt.savefig(f'{ds_name}_Comparisons.png', dpi=300)
    plt.close()

print("Готово! Графики сохранены в текущую папку.")