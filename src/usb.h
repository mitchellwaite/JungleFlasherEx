// The parts of libusb-win32 0.1.x's usb.h that JungleFlasher's USB code uses, written from the
// library's documented API and checked against the reference: usb_bus is 532 bytes (ns0.GStruct8),
// usb_device 556 (ns0.GStruct9), and every access through them carries the `unaligned. 1` prefix,
// so the structures are byte-packed, as libusb-win32 declares them. JungleFlasher imports the
// functions from libusb0.dll (pilot\libusb0.def makes the import library).

#ifndef __USB_H__
#define __USB_H__

#include <stdlib.h>
#include <windows.h>

// The Windows headers define `interface` (as `struct`); libusb-win32's header removes it too.
#ifdef interface
#undef interface
#endif

#define LIBUSB_PATH_MAX 512

#include <pshpack1.h>

struct usb_device_descriptor {
	unsigned char  bLength;
	unsigned char  bDescriptorType;
	unsigned short bcdUSB;
	unsigned char  bDeviceClass;
	unsigned char  bDeviceSubClass;
	unsigned char  bDeviceProtocol;
	unsigned char  bMaxPacketSize0;
	unsigned short idVendor;
	unsigned short idProduct;
	unsigned short bcdDevice;
	unsigned char  iManufacturer;
	unsigned char  iProduct;
	unsigned char  iSerialNumber;
	unsigned char  bNumConfigurations;
};

struct usb_config_descriptor;

struct usb_device {
	struct usb_device *next, *prev;
	char filename[LIBUSB_PATH_MAX];
	struct usb_bus *bus;
	struct usb_device_descriptor descriptor;
	struct usb_config_descriptor *config;
	void *dev;
	unsigned char devnum;
	unsigned char num_children;
	struct usb_device **children;
};

struct usb_bus {
	struct usb_bus *next, *prev;
	char dirname[LIBUSB_PATH_MAX];
	struct usb_device *devices;
	unsigned long location;
	struct usb_device *root_dev;
};

// An opaque handle. The release's signatures have void** where usb_dev_handle* is used, so JungleFlasher's
// usb.h made it a void*, not an incomplete struct as libusb-win32's own header does.
typedef void* usb_dev_handle;

#include <poppack.h>

#ifdef __cplusplus
extern "C" {
#endif

usb_dev_handle *usb_open(struct usb_device *dev);
int usb_close(usb_dev_handle *dev);
int usb_bulk_write(usb_dev_handle *dev, int ep, char *bytes, int size, int timeout);
int usb_bulk_read(usb_dev_handle *dev, int ep, char *bytes, int size, int timeout);
int usb_set_configuration(usb_dev_handle *dev, int configuration);
int usb_claim_interface(usb_dev_handle *dev, int interface);
int usb_release_interface(usb_dev_handle *dev, int interface);
void usb_init(void);
void usb_set_debug(int level);
int usb_find_busses(void);
int usb_find_devices(void);
struct usb_bus *usb_get_busses(void);

#ifdef __cplusplus
}
#endif

#endif
