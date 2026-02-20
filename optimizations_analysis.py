import matplotlib.pyplot as plt;
import numpy as np
import pandas as pd
import pandasgui as pgui

class GraphicsGenerator():
    def __init__(self):
        self.paths = []
        self.paths.append("obtained_data/neopt.txt")
        self.paths.append("obtained_data/opt_m.txt")
        self.paths.append("obtained_data/blas.txt")
        self.paths.append("obtained_data/first_opt.txt")
        self.paths.append("obtained_data/second_opt.txt")
        self.paths.append("obtained_data/third_opt.txt")
        self.paths.append("obtained_data/fourth_opt.txt")

    def parse_file(self, filepath):
        with open(filepath, "r") as file:
            data_list = file.readlines()

            dataset_lengths = []
            times = []

            for data in data_list:
                components = data.split(" ")
                number_component = components[1]
                time_component = components[2]

                stringed_dataset_length = number_component.split("=:")[0][2:-1]
                stringed_time = time_component.split("=")[1]

                dataset_lengths.append(stringed_dataset_length)

                if stringed_dataset_length != "1000":
                    stringed_time = stringed_time[0:-2]

                times.append(stringed_time)

        return [dataset_lengths, times]

    def compute_graphics_info(self, filepath):
        dataset_length = self.parse_file(filepath)[0]
        times = self.parse_file(filepath)[1]

        return [np.array(dataset_length), np.array(times)]

    def graphics_generator(self):  
        neopt_info = self.compute_graphics_info(self.paths[0])
        opt_info = self.compute_graphics_info(self.paths[1])
        blas_info = self.compute_graphics_info(self.paths[2])   

        dataset_lengths = neopt_info[0]
        data_dictionary = {
            "Timp Neoptimizat" : neopt_info[1],
            "Timp Optimizat" : opt_info[1],
            "Timp Blas": blas_info[1]
        }

        df = pd.DataFrame(data_dictionary)
        df['Timp Neoptimizat'] = pd.to_numeric(df['Timp Neoptimizat'], downcast='integer', errors='coerce')
        df['Timp Optimizat'] = pd.to_numeric(df['Timp Optimizat'], downcast='integer', errors='coerce')
        df['Timp Blas'] = pd.to_numeric(df['Timp Blas'], downcast='integer', errors='coerce')
        
        numeric_lengths = []
        for num in dataset_lengths:
            numeric_lengths.append(int(num))

        print(numeric_lengths)
        df.plot()
        plt.title("Analiză comparativă a timpilor implementărilor operațiilor matriceale")
        plt.xlabel("Dimensiunea matricilor 2D (ordinul sutelor)")
        plt.ylabel("Timpul rulării (secunde)")

        df = df.cumsum()
        plt.grid(True)
        plt.show()

        performace_table = pd.DataFrame(data_dictionary)
        performace_table['Timp Neoptimizat'] = pd.to_numeric(performace_table['Timp Neoptimizat'], downcast='integer', errors='coerce')
        performace_table['Timp Optimizat'] = pd.to_numeric(performace_table['Timp Optimizat'], downcast='integer', errors='coerce')
        performace_table['Timp Blas'] = pd.to_numeric(performace_table['Timp Blas'], downcast='integer', errors='coerce')
        performace_table['N'] = numeric_lengths

        pgui.show(performace_table)

    def first_optimization(self, index):
        first_opt_info = self.compute_graphics_info(self.paths[index])
        dataset_lengths = first_opt_info[0]

        numeric_lengths = []
        for num in dataset_lengths:
            numeric_lengths.append(int(num))
        data_dictionary = {
            "N" : numeric_lengths,
            "Timp Rulare" : first_opt_info[1]
        }

        performace_table = pd.DataFrame(data_dictionary)
        performace_table['Timp Rulare'] = pd.to_numeric(performace_table['Timp Rulare'], downcast='integer', errors='coerce')

        pgui.show(performace_table)
    
    def optimization_sumarization(self):
        first_opt = self.compute_graphics_info(self.paths[3])
        second_opt = self.compute_graphics_info(self.paths[4])
        third_opt = self.compute_graphics_info(self.paths[5])   
        fourth_opt = self.compute_graphics_info(self.paths[6])
        fifth_opt = self.compute_graphics_info(self.paths[1])

        dataset_lengths = first_opt[0]
        data_dictionary = {
            "Timp Optimizare 1" : first_opt[1],
            "Timp Optimizare 2" : second_opt[1],
            "Timp Optimizare 3": third_opt[1],
            "Timp Optimizare 4": fourth_opt[1],
            "Timp Optimizare 5": fifth_opt[1],
        }

        df = pd.DataFrame(data_dictionary)
        df['Timp Optimizare 1'] = pd.to_numeric(df['Timp Optimizare 1'], downcast='integer', errors='coerce')
        df['Timp Optimizare 2'] = pd.to_numeric(df['Timp Optimizare 2'], downcast='integer', errors='coerce')
        df['Timp Optimizare 3'] = pd.to_numeric(df['Timp Optimizare 3'], downcast='integer', errors='coerce')
        df['Timp Optimizare 4'] = pd.to_numeric(df['Timp Optimizare 4'], downcast='integer', errors='coerce')
        df['Timp Optimizare 5'] = pd.to_numeric(df['Timp Optimizare 5'], downcast='integer', errors='coerce')

        numeric_lengths = []
        for num in dataset_lengths:
            numeric_lengths.append(int(num))

        print(numeric_lengths)
        df.plot()
        plt.title("Analiză comparativă a timpilor implementărilor operațiilor matriceale")
        plt.xlabel("Dimensiunea matricilor 2D (ordinul sutelor)")
        plt.ylabel("Timpul rulării (secunde)")

        df = df.cumsum()
        plt.grid(True)
        plt.show()

    def generate_drefcache_plotbars(self):

        d_ref_dictionary = {
            "Implementation Type" : ["BLAS", "Neoptimizat", "Optimizat"],
            "D Ref": [179208611, 5151676760, 108572100]
        }
    
        d_ref_table = pd.DataFrame(d_ref_dictionary)
        d_ref_table['D Ref'] = pd.to_numeric(d_ref_table['D Ref'], downcast='integer', errors='coerce')

        pgui.show(d_ref_table)

    def generate_branch_cache_plotbars(self):
        branch_ref_dictionary = {
            "Implementation Type" : ["BLAS", "Neoptimizat", "Optimizat"],
            "Branches": [9284531, 261982909, 67758248]
        }
        branches_table = pd.DataFrame(branch_ref_dictionary)
        branches_table['Branches'] = pd.to_numeric(branches_table['Branches'], downcast='integer', errors='coerce')

        pgui.show(branches_table)

    def generate_irefcache_plotbars(self):

        i_ref_dictionary = {
            "Implementation Type" : ["BLAS", "Neoptimizat", "Optimizat"],
            "I Ref": [487178933, 10301173047, 2527402878]
        }

        i_ref_table = pd.DataFrame(i_ref_dictionary)
        i_ref_table['I Ref'] = pd.to_numeric(i_ref_table['I Ref'], downcast='integer', errors='coerce')

        pgui.show(i_ref_table)

def main():
    new_generator = GraphicsGenerator()
    # new_generator.first_optimization(1)
    # new_generator.optimization_sumarization()
    new_generator.generate_irefcache_plotbars()

if __name__ == "__main__":
    main()