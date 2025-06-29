from bridges.bridges import Bridges
from bridges.data_src_dependent.data_source import *
import sys
import random
import matplotlib.pyplot as plt
import numpy as np



def sortEarthquakeByMag(my_list):
    """
    Sorts a list of Earthquake objects by magnitude in descending order.
    """
    my_list.sort(key=lambda x: x.magnitude, reverse=True)
    return my_list

def sortEarthquakeByDate(my_list):
    """
    Sorts a list of Earthquake objects by date in descending order.
    """
    my_list.sort(key=lambda x: x.time, reverse=True)
    return my_list

def makeScatterPlot(my_list):
    """
    Creates a scatter plot of earthquakes based on their magnitude and latitude,
    with higher magnitude points being darker in color.
    """
    latitudes = [quake.latit for quake in my_list]
    magnitudes = [quake.magnitude for quake in my_list]

    # Normalize magnitudes for color intensity
    colors = [magnitude / max(magnitudes) for magnitude in magnitudes]
    
    plt.scatter(latitudes, magnitudes, c=colors, cmap='Blues', alpha=0.7)
    plt.title("Earthquakes Scatter Plot")
    plt.xlabel("Latitude")
    plt.ylabel("Magnitude")
    plt.grid(True)
    plt.show()
    
    
def makeBarChart(my_list):
    """
    Creates a horizontal bar chart showing the number of earthquakes
    in different magnitude ranges.
    """
    # Define magnitude ranges
    ranges = ["0.0-1.0", "1.0-2.0", "2.0-3.0", "3.0-4.0", "4.0-5.0", 
              "5.0-6.0", "6.0-7.0", "7.0-8.0", "8.0-9.0"]
    
    # Initialize a list to count earthquakes in each range
    counts = [0] * len(ranges)
    
    # Count earthquakes in each range
    for quake in my_list:
        magnitude = quake.magnitude
        if 0.0 <= magnitude < 1.0:
            counts[0] += 1
        elif 1.0 <= magnitude < 2.0:
            counts[1] += 1
        elif 2.0 <= magnitude < 3.0:
            counts[2] += 1
        elif 3.0 <= magnitude < 4.0:
            counts[3] += 1
        elif 4.0 <= magnitude < 5.0:
            counts[4] += 1
        elif 5.0 <= magnitude < 6.0:
            counts[5] += 1
        elif 6.0 <= magnitude < 7.0:
            counts[6] += 1
        elif 7.0 <= magnitude < 8.0:
            counts[7] += 1
        elif 8.0 <= magnitude <= 9.0:
            counts[8] += 1
    
    # Create the horizontal bar chart
    plt.barh(ranges, counts, color='skyblue')
    plt.xlabel("Number of Earthquakes")
    plt.title("Earthquakes Across Magnitude Ranges")
    plt.gca().invert_yaxis()  # Invert y-axis to have the highest range on top
    plt.show()


def main():

    # create the Bridges object, set credentials
    bridges = Bridges(0, "dgurin", "607387249817")

    # get 100 earthquake records
    my_list = get_earthquake_usgs_data(100)
    
    
    sortEarthquakeByMag(my_list)
    # set the strongest earthquake
    strongest_quake = my_list[0]
    print("Earthquakes sorted by magnitude:")
    for quake in my_list[:10]:
        print("Magnitude: " + str(quake.magnitude))
        print("Date: " + str(quake.time))
        print("Location:" + str(quake.location))
        print("Lat/Long:" + str(quake.latit) + "," + str(quake.longit))
        print()
    print("------------------------------------------------------------")
    sortEarthquakeByDate(my_list)
    # set the most recent earthquake
    most_recent_quake = my_list[0]
    print("Earthquakes sorted by date:")

    for quake in my_list[:10]:
        print("Magnitude: " + str(quake.magnitude))
        print("Date: " + str(quake.time))
        print("Location:" + str(quake.location))
        print("Lat/Long:" + str(quake.latit) + "," + str(quake.longit))
        print()
    
    
    # make the scatter plot and bar chart    
    makeScatterPlot(my_list)
    makeBarChart(my_list)
    
    
    # print the strongest and most recent earthquakes
    print("------------------------------------------------------------")
    print("The strongest earthquake recorded was:")
    print("Magnitude: " + str(strongest_quake.magnitude))
    print("Date: " + str(strongest_quake.time))
    print("Location: " + str(strongest_quake.location))
    print("Lat/Long: " + str(strongest_quake.latit) + "," + str(strongest_quake.longit))
    print("------------------------------------------------------------")
    print("The most recent earthquake recorded was:")
    print("Magnitude: " + str(most_recent_quake.magnitude))
    print("Date: " + str(most_recent_quake.time))
    print("Location: " + str(most_recent_quake.location))
    print("Lat/Long: " + str(most_recent_quake.latit) + "," + str(most_recent_quake.longit))



if __name__ == "__main__":
    main()