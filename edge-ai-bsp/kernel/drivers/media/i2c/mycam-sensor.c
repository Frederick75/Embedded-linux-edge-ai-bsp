// SPDX-License-Identifier: GPL-2.0
#include <linux/clk.h>
#include <linux/gpio/consumer.h>
#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/mutex.h>
#include <linux/regulator/consumer.h>
#include <media/v4l2-device.h>
#include <media/v4l2-subdev.h>
struct mycam_mode { u32 width; u32 height; u32 code; u32 fps; };
struct mycam { struct i2c_client *client; struct v4l2_subdev sd; struct media_pad pad; struct mutex lock; struct clk *xclk; struct gpio_desc *reset_gpio; struct regulator_bulk_data supplies[2]; const struct mycam_mode *cur_mode; bool streaming; };
static inline struct mycam *to_mycam(struct v4l2_subdev *sd){ return container_of(sd, struct mycam, sd); }
static const struct mycam_mode mycam_modes[] = { {1280,720,MEDIA_BUS_FMT_UYVY8_2X8,30}, {1920,1080,MEDIA_BUS_FMT_UYVY8_2X8,30}, };
static int mycam_write_reg(struct i2c_client *client, u16 reg, u8 val){ dev_dbg(&client->dev, "write reg 0x%04x = 0x%02x\n", reg, val); return 0; }
static int mycam_s_power(struct v4l2_subdev *sd, int on){ return 0; }
static int mycam_set_fmt(struct v4l2_subdev *sd, struct v4l2_subdev_state *state, struct v4l2_subdev_format *fmt){ struct mycam *cam=to_mycam(sd); fmt->format.width=mycam_modes[0].width; fmt->format.height=mycam_modes[0].height; fmt->format.code=mycam_modes[0].code; fmt->format.field=V4L2_FIELD_NONE; mutex_lock(&cam->lock); cam->cur_mode=&mycam_modes[0]; mutex_unlock(&cam->lock); return 0; }
static int mycam_get_fmt(struct v4l2_subdev *sd, struct v4l2_subdev_state *state, struct v4l2_subdev_format *fmt){ struct mycam *cam=to_mycam(sd); const struct mycam_mode *m=cam->cur_mode?cam->cur_mode:&mycam_modes[0]; fmt->format.width=m->width; fmt->format.height=m->height; fmt->format.code=m->code; fmt->format.field=V4L2_FIELD_NONE; return 0; }
static int mycam_s_stream(struct v4l2_subdev *sd, int enable){ struct mycam *cam=to_mycam(sd); int ret=0; mutex_lock(&cam->lock); if(enable && !cam->streaming){ ret=mycam_write_reg(cam->client,0x0100,0x01); if(!ret) cam->streaming=true; } else if(!enable && cam->streaming){ ret=mycam_write_reg(cam->client,0x0100,0x00); if(!ret) cam->streaming=false; } mutex_unlock(&cam->lock); return ret; }
static const struct v4l2_subdev_video_ops mycam_video_ops = { .s_stream = mycam_s_stream, };
static const struct v4l2_subdev_core_ops mycam_core_ops = { .s_power = mycam_s_power, };
static const struct v4l2_subdev_pad_ops mycam_pad_ops = { .set_fmt = mycam_set_fmt, .get_fmt = mycam_get_fmt, };
static const struct v4l2_subdev_ops mycam_subdev_ops = { .core=&mycam_core_ops, .video=&mycam_video_ops, .pad=&mycam_pad_ops, };
static int mycam_probe(struct i2c_client *client){ struct mycam *cam; int ret; cam=devm_kzalloc(&client->dev,sizeof(*cam),GFP_KERNEL); if(!cam) return -ENOMEM; cam->client=client; cam->supplies[0].supply="avdd"; cam->supplies[1].supply="dvdd"; devm_regulator_bulk_get(&client->dev, ARRAY_SIZE(cam->supplies), cam->supplies); cam->xclk = devm_clk_get_optional(&client->dev, NULL); cam->reset_gpio = devm_gpiod_get_optional(&client->dev, "reset", GPIOD_OUT_LOW); mutex_init(&cam->lock); cam->cur_mode=&mycam_modes[0]; v4l2_i2c_subdev_init(&cam->sd, client, &mycam_subdev_ops); cam->sd.flags |= V4L2_SUBDEV_FL_HAS_DEVNODE; cam->pad.flags = MEDIA_PAD_FL_SOURCE; cam->sd.entity.function = MEDIA_ENT_F_CAM_SENSOR; ret=media_entity_pads_init(&cam->sd.entity,1,&cam->pad); if(ret) return ret; ret=v4l2_async_register_subdev(&cam->sd); if(ret) media_entity_cleanup(&cam->sd.entity); return ret; }
static void mycam_remove(struct i2c_client *client){ struct v4l2_subdev *sd=i2c_get_clientdata(client); struct mycam *cam=to_mycam(sd); v4l2_async_unregister_subdev(sd); media_entity_cleanup(&sd->entity); mutex_destroy(&cam->lock); }
static const struct of_device_id mycam_of_match[] = { { .compatible="myvendor,mycam123" }, { } }; MODULE_DEVICE_TABLE(of, mycam_of_match);
static struct i2c_driver mycam_driver = { .driver = { .name="mycam-sensor", .of_match_table=mycam_of_match, }, .probe = mycam_probe, .remove = mycam_remove, };
module_i2c_driver(mycam_driver);
MODULE_DESCRIPTION("MyCam V4L2 sensor driver skeleton"); MODULE_LICENSE("GPL");
