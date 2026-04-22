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
square = grayConversion(np.asarray(Image.open('../testimages/image4_scaled.jpg')))
print(repr(square))

fig, ax = plt.subplots(nrows=2, ncols=2)

# print the input array
# imgplotbase = plt.imshow(square)

# Compute the Hessian matrix components
Hrr, Hrc, Hcc = hessian_matrix(square, sigma=0.1, order='rc', use_gaussian_derivatives=False)

square_radius = 20

#image dilation
result = np.empty((244,324),dtype=np.uint8)
print(repr(result))
for x in range(324):
    for y in range(244):
        startx = max(0,x - square_radius)
        endx = min(323,x + square_radius)
        starty = max(0,y - square_radius)
        endy = min(243,y + square_radius)
        loc = 0
        #print(x, y, startx, endx, starty, endy)
        for i in range(startx,endx):
            for j in range(starty,endy):
                loc = max(loc,square[j, i])
        result[y, x] = loc

diff = square - result
circles = square
ax[1,1].imshow(circles)

locations = []
for x in range(324):
    for y in range(244):
        if(diff[y, x] == 0 and square[y,x] != 0):
            locations.append([x, y, square[y, x]])

print(locations)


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
