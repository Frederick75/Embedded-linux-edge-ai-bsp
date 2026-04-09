// SPDX-License-Identifier: GPL-2.0
#include <linux/module.h>
#include <sound/soc.h>
static int myboard_hw_params(struct snd_pcm_substream *substream, struct snd_pcm_hw_params *params){ return 0; }
static const struct snd_soc_ops myboard_ops = { .hw_params = myboard_hw_params, };
SND_SOC_DAILINK_DEFS(link, DAILINK_COMP_ARRAY(COMP_CPU("my-i2s")), DAILINK_COMP_ARRAY(COMP_CODEC("mycodec.0-001a","mycodec-hifi")), DAILINK_COMP_ARRAY(COMP_PLATFORM("my-i2s")));
static struct snd_soc_dai_link myboard_dai_links[] = { { .name="myboard-audio", .stream_name="Playback/Capture", .ops=&myboard_ops, SND_SOC_DAILINK_REG(link), }, };
static struct snd_soc_card myboard_card = { .name="myboard-card", .owner=THIS_MODULE, .dai_link=myboard_dai_links, .num_links=ARRAY_SIZE(myboard_dai_links), };
static int myboard_audio_probe(struct platform_device *pdev){ myboard_card.dev=&pdev->dev; return devm_snd_soc_register_card(&pdev->dev,&myboard_card); }
static const struct of_device_id myboard_audio_of_match[] = { { .compatible="mycompany,myboard-audio" }, {} }; MODULE_DEVICE_TABLE(of, myboard_audio_of_match);
static struct platform_driver myboard_audio_driver = { .probe=myboard_audio_probe, .driver={ .name="myboard-audio", .of_match_table=myboard_audio_of_match, }, };
module_platform_driver(myboard_audio_driver);
MODULE_LICENSE("GPL");
