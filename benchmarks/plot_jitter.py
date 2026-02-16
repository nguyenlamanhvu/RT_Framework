import matplotlib.pyplot as plt
import numpy as np
import sys
import os

def plot_jitter(input_path, output_image):
    if not os.path.exists(input_path):
        print(f"Error: File '{input_path}' not found!")
        return
    try:
        data = np.loadtxt(input_path) / 1000.0 
    except Exception as e:
        print(f"Error loading data: {e}")
        return

    plt.figure(figsize=(14, 6))

    # Subplot 1: Jitter over Time
    plt.subplot(1, 2, 1)
    plt.plot(data, color='blue', linewidth=0.3, alpha=0.8)
    avg_val = np.mean(data)
    plt.axhline(y=avg_val, color='r', linestyle='--', label=f'Avg: {avg_val:.2f}us')
    plt.title(f'Jitter over Time ({os.path.basename(input_path)})')
    plt.xlabel('Iteration')
    plt.ylabel('Jitter (us)')
    plt.legend()
    plt.grid(True, alpha=0.3)

    # Subplot 2: Histogram
    plt.subplot(1, 2, 2)
    plt.hist(data, bins=100, color='green', alpha=0.7, edgecolor='black')
    plt.title('Jitter Distribution Histogram')
    plt.xlabel('Jitter (us)')
    plt.ylabel('Frequency (Log Scale)')
    plt.yscale('log') 
    plt.grid(True, alpha=0.3)

    plt.tight_layout()
    
    plt.savefig(output_image, dpi=300)
    print(f"Analysis saved to: {output_image}")
    plt.show()

if __name__ == "__main__":
    input_file = sys.argv[1] if len(sys.argv) > 1 else 'jitter_data.txt'
    output_file = sys.argv[2] if len(sys.argv) > 2 else 'jitter_analysis.png'
    
    plot_jitter(input_file, output_file)