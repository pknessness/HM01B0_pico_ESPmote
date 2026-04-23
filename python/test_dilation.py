from skimage.feature import hessian_matrix
import numpy as np
from skimage import io
from PIL import Image
import matplotlib.pyplot as plt
from matplotlib.patches import Circle

def grayConversion(image):
    grayValue = 0.07 * image[:,:,2] + 0.72 * image[:,:,1] + 0.21 * image[:,:,0]
    gray_img = grayValue.astype(np.uint8)
    return gray_img

# Create a 5x5 NumPy array to represent a 2D image filled with zeros
square = grayConversion(np.asarray(Image.open('../testimages/image5.jpg')))
print(repr(square))

fig, ax = plt.subplots(nrows=2, ncols=2)

# print the input array
# imgplotbase = plt.imshow(square)

# Compute the Hessian matrix components
Hrr, Hrc, Hcc = hessian_matrix(square, sigma=0.1, order='rc', use_gaussian_derivatives=False)

square_radius = 5

#image dilation
result = np.empty((61,81),dtype=np.uint8)
diff = np.empty((61,81),dtype=np.uint8)
print(repr(result))
for xp in range(0,81):
    for yp in range(0,61):
        x = xp * 4;
        y = yp * 4;
        # print(x, y)
        startx = max(0,xp - square_radius)
        endx = min(80,xp + square_radius)
        starty = max(0,yp - square_radius)
        endy = min(60,yp + square_radius)
        loc = 0
        # print(x, y, startx, endx, starty, endy)
        for i in range(startx,endx):
            for j in range(starty,endy):
                loc = max(loc,square[j*4, i*4])
        result[yp, xp] = loc
        diff[yp, xp] = square[y,x] - loc

# diff = square - result
circles = square
# ax[1,1].imshow(circles)
R = np.stack((square,square, square), axis=2)

locations = []
for x in range(81):
    for y in range(61):
        if(diff[y, x] == 0 and square[y*4,x*4] > 64):
            if(len(locations) == 0):
                locations.append([x*4, y*4])
            else:
                do = True

                for loc in locations:
                    # print(loc, x*4, y*4)
                    if(abs(loc[0] - x*4) < 20 and abs(loc[1] - y*4) < 20):
                        do = False
                if(do):
                    locations.append([x*4, y*4])


print(locations)

top4 = [[],[],[],[]]
index4 = [-1,-1,-1,-1]

if(len(locations) <= 4):
    top4 = locations
else:
    for i in range(4):
        index = 0
        for l in range(len(locations)):
            if(index4[0] != l and index4[1] != l and index4[2] != l):
                # print ("top4:",top4,"i4:", index4, "l:",l,"m:", index, "", square[locations[l][1],locations[l][0]], square[locations[index][1],locations[index][0]])
                if(square[locations[l][1],locations[l][0]] > square[locations[index][1],locations[index][0]]):
                    index = l
                    # print('indexl', l)
        top4[i] = locations[index]
        index4[i] = index

mass_radius = 20

for top in top4:
    startx = max(0,top[0] - mass_radius)
    endx = min(323,top[0] + mass_radius)
    starty = max(0,top[1] - mass_radius)
    endy = min(243,top[1] + mass_radius)
    mass = 0
    moment_mass_x = 0
    moment_mass_y = 0
    for i in range(startx,endx):
        for j in range(starty,endy):
            # print(mass, moment_mass_x, moment_mass_y)
            mass += int(square[j, i])
            moment_mass_y += (int(square[j, i]) * (j - top[1]))
            moment_mass_x += (int(square[j, i]) * (i - top[0]))

    print(moment_mass_x/mass,moment_mass_y/mass)
    R[int(top[1] + moment_mass_y/mass), int(top[0] + moment_mass_x/mass)] = [255,0,0]




print(top4)
# Print the Hessian matrix components
# print("Hessian Matrix Elements:")
# print("Hrr:")
# print(Hrr)
# print("Hrc:")
# print(Hrc)
# print("Hcc:")
# print(Hcc)

# imgplot_rr = plt.imshow(Hrr)
# imgplot_rc = plt.imshow(Hrc)
# imgplot_cc = plt.imshow(Hcc)

ax[0,0].imshow(square)
# ax[0,1].imshow(Hrr)
# ax[1,0].imshow(Hrc)
# ax[1,1].imshow(Hcc)
# image_max = ndi.maximum_filter(square, size=20, mode='constant')

ax[0,1].imshow(result)
ax[1,0].imshow(diff)
ax[1,1].imshow(R)

plt.show()

# # Read an image as a grayscale image
# img_array = io.imread('../testimages/image2_scaled.jpg')
#
# # Get the value of the pixel at the 10th row and 20th column
# pixel_value = img_array[10, 20]
# print('The pixel at the 10th row and 20th column of the image array', pixel_value)
#
# # Set value 0 to the pixel at the 3rd row and 10th column
# img_array[3, 10] = 0
#
# # Select a region in the image
# roi = img_array[100:200, 200:300]
#
# # Set the pixel values in the selected region to red (255, 0, 0)
# roi[:] = (255, 0, 0)
#
# # Display the modified image
# io.imshow(img_array)
# io.show()
