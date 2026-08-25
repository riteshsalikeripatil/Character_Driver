#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/uaccess.h>

#define DEVICE_NAME "mychardev"
#define CLASS_NAME  "mychar"
#define BUFFER_SIZE 1024

static dev_t dev_number;
static struct cdev my_cdev;
static struct class *my_class;
static struct device *my_device;

static char device_buffer[BUFFER_SIZE];
static size_t data_size;

static int mychardev_open(struct inode *inode, struct file *file)
{
    pr_info("mychardev: device opened\n");
    return 0;
}

static ssize_t mychardev_read(struct file *file,
                              char __user *user_buffer,
                              size_t count,
                              loff_t *offset)
{
    size_t bytes_to_copy;

    if (*offset >= data_size)
        return 0;

    bytes_to_copy = data_size - *offset;
    if (count < bytes_to_copy)
        bytes_to_copy = count;

    if (copy_to_user(user_buffer,
                     device_buffer + *offset,
                     bytes_to_copy))
        return -EFAULT;

    *offset += bytes_to_copy;

    pr_info("mychardev: read %zu bytes\n", bytes_to_copy);
    return bytes_to_copy;
}

static ssize_t mychardev_write(struct file *file,
                               const char __user *user_buffer,
                               size_t count,
                               loff_t *offset)
{
    size_t bytes_to_copy = count;

    if (bytes_to_copy > BUFFER_SIZE - 1)
        bytes_to_copy = BUFFER_SIZE - 1;

    if (copy_from_user(device_buffer, user_buffer, bytes_to_copy))
        return -EFAULT;

    device_buffer[bytes_to_copy] = '\0';
    data_size = bytes_to_copy;

    pr_info("mychardev: wrote %zu bytes\n", bytes_to_copy);
    return bytes_to_copy;
}

static int mychardev_release(struct inode *inode, struct file *file)
{
    pr_info("mychardev: device closed\n");
    return 0;
}

static const struct file_operations mychardev_fops = {
    .owner   = THIS_MODULE,
    .open    = mychardev_open,
    .read    = mychardev_read,
    .write   = mychardev_write,
    .release = mychardev_release,
};

static int __init mychardev_init(void)
{
    int ret;

    pr_info("mychardev: initializing driver\n");

    ret = alloc_chrdev_region(&dev_number, 0, 1, DEVICE_NAME);
    if (ret < 0)
        return ret;

    pr_info("mychardev: major=%d minor=%d\n",
            MAJOR(dev_number), MINOR(dev_number));

    cdev_init(&my_cdev, &mychardev_fops);
    my_cdev.owner = THIS_MODULE;

    ret = cdev_add(&my_cdev, dev_number, 1);
    if (ret < 0)
        goto unregister_region;

    my_class = class_create(CLASS_NAME);
    if (IS_ERR(my_class)) {
        ret = PTR_ERR(my_class);
        goto delete_cdev;
    }

    my_device = device_create(my_class, NULL, dev_number, NULL, DEVICE_NAME);
    if (IS_ERR(my_device)) {
        ret = PTR_ERR(my_device);
        goto destroy_class;
    }

    pr_info("mychardev: driver loaded successfully\n");
    return 0;

destroy_class:
    class_destroy(my_class);
delete_cdev:
    cdev_del(&my_cdev);
unregister_region:
    unregister_chrdev_region(dev_number, 1);
    return ret;
}

static void __exit mychardev_exit(void)
{
    device_destroy(my_class, dev_number);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_number, 1);

    pr_info("mychardev: driver unloaded\n");
}

module_init(mychardev_init);
module_exit(mychardev_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Ritesh");
MODULE_DESCRIPTION("Basic Character Device Driver");
MODULE_VERSION("1.0");
