# import sys, csv

# def load(path):
#     d = {}
#     total = 0
#     with open(path, newline='') as f:
#         r = csv.DictReader(f)
#         for row in r:
#             fn = row['function']
#             ns = int(row['total_ns'])
#             total += ns
#             d[fn] = d.get(fn, 0) + ns
#     return d, total

# if len(sys.argv) not in (2,3):
#     print("usage: compare.py A.csv [B.csv]")
#     sys.exit(1)

# A, Atot = load(sys.argv[1])

# def show(title, D, Tot):
#     print(f"\n== {title} ==")
#     items = sorted(D.items(), key=lambda x: x[1], reverse=True)
#     print("rank,function,%time,calls?")
#     for i,(k,v) in enumerate(items,1):
#         pct = (v/Tot*100) if Tot else 0
#         print(f"{i},{k},{pct:.2f},?")

# show("A", A, Atot)

# if len(sys.argv)==3:
#     B, Btot = load(sys.argv[2])
#     show("B", B, Btot)
#     # side-by-side delta
#     keys = sorted(set(A)|set(B))
#     print("\nfunction,%A,%B,delta_pp")
#     for k in keys:
#         pa = (A.get(k,0)/Atot*100) if Atot else 0
#         pb = (B.get(k,0)/Btot*100) if Btot else 0
#         print(f"{k},{pa:.2f},{pb:.2f},{(pb-pa):+.2f}")

import sys
import csv

def load_profile_data(csv_path):
    """
    Load profiling data from a CSV file.
    
    Args:
        csv_path (str): Path to the CSV file.
        
    Returns:
        Tuple[dict, int]: Dictionary mapping function names to total nanoseconds,
                          and the total nanoseconds for all functions.
    """
    function_times = {}
    total_time_ns = 0

    with open(csv_path, newline='') as f:
        reader = csv.DictReader(f)
        for row in reader:
            function_name = row['function']
            time_ns = int(row['total_ns'])
            total_time_ns += time_ns
            function_times[function_name] = function_times.get(function_name, 0) + time_ns

    return function_times, total_time_ns


def print_profile_summary(title, function_times, total_time_ns):
    """
    Print a summary of profiling data for a single CSV.
    """
    print(f"\n== {title} ==")
    sorted_functions = sorted(function_times.items(), key=lambda x: x[1], reverse=True)
    
    print("rank,function,%time,total_ns")
    for rank, (function_name, time_ns) in enumerate(sorted_functions, 1):
        percent_time = (time_ns / total_time_ns * 100) if total_time_ns else 0
        print(f"{rank},{function_name},{percent_time:.2f},{time_ns}")


def compare_profiles(profile_a, total_a, profile_b, total_b):
    """
    Compare two profiling datasets side-by-side and show the % difference.
    """
    all_functions = sorted(set(profile_a) | set(profile_b))

    print("\nfunction,%time_A,%time_B,delta_%")
    for function_name in all_functions:
        percent_a = (profile_a.get(function_name, 0) / total_a * 100) if total_a else 0
        percent_b = (profile_b.get(function_name, 0) / total_b * 100) if total_b else 0
        delta = percent_b - percent_a
        print(f"{function_name},{percent_a:.2f},{percent_b:.2f},{delta:+.2f}")


if __name__ == "__main__":
    if len(sys.argv) not in (2, 3):
        print("Usage: compare.py profile_A.csv [profile_B.csv]")
        sys.exit(1)

    profile_a, total_a = load_profile_data(sys.argv[1])
    print_profile_summary("Profile A", profile_a, total_a)

    if len(sys.argv) == 3:
        profile_b, total_b = load_profile_data(sys.argv[2])
        print_profile_summary("Profile B", profile_b, total_b)
        compare_profiles(profile_a, total_a, profile_b, total_b)
