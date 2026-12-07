
import tkinter as tk
from tkinter import ttk
import subprocess

root = tk.Tk()
root.title("Student Management System")
root.geometry("700x400")

columns = ("ID", "Name", "Age", "Attendance", "Marks")

table = ttk.Treeview(root, columns=columns, show="headings")

for col in columns:
    table.heading(col, text=col)
    table.column(col, width=130)

table.pack(fill="both", expand=True, padx=10, pady=10)

def refresh():
    table.delete(*table.get_children())

    result = subprocess.run(
        ["./main", "view"],
        capture_output=True,
        text=True
    )

    for line in result.stdout.strip().split("\n"):
        if line:
            table.insert("", "end", values=line.split(","))

tk.Button(root, text="Refresh", command=refresh).pack(pady=5)

refresh()

root.mainloop()
