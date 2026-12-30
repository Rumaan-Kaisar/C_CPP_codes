
# import os

# Directory: List of the folders you want to create
file_names = [
    "ch14_01_namespaces",
    "ch14_02_conversion_fn",
    "ch14_03_static_class_members",
    "ch14_04_const_member_fn_mutable",
    "ch14_05_constructors",
    "ch14_06_linkage_specifiers_asm",
    "ch14_07_array_based_io",
    "ch14_08_stl_overview",
    "ch14_09_container_class",
    "ch14_10_vectors",
    "ch14_11_lists",
    "ch14_12_maps",
    "ch14_13_algorithms",
    "ch14_14_string_class"
]

# Parent Directory path
# parent_dir = "D:/Pycharm projects/GeeksForGeeks/Authors"

# Path
# path = os.path.join(parent_dir, directory)
for i in range (0, len(file_names)):
    # path = "./"+directories[i]
    # Create the files
    try:
        # os.makedirs(path, exist_ok = True)
        with open(f"{file_names[i]}.cpp", "w") as f:     # creates an empty 'c++'
            f.write("\n/*  ------------------------    chapter    ------------------------\n*/  \n")
        print(f"{file_names[i]}.cpp is created sucuessfully")
    except:
        print("files '%s' can not be created" % file_names[i])

# run windows cmd/terminal inside the working directory

# python file_creator.py


