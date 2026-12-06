#pragma once
#include <cstdint>

// Auto-generated 7-feature RandomForest (120 trees, 6 classes)
// Feature order: [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]
namespace Eloquent {
    namespace ML {
        namespace Port {
            class RandomForest {
                public:
                    int predict(float *x) {
                        uint16_t votes[6] = { 0 };
                        // tree #1
                        if (x[4] <= 165.763374f) {
                            if (x[2] <= 69.128754f) {
                                if (x[1] <= 9.930114f) {
                                    if (x[2] <= 36.476007f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.919126f) {
                                        votes[2] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[0] <= 2.201295f) {
                                if (x[3] <= 479.881546f) {
                                    if (x[5] <= 475.148605f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    if (x[4] <= 469.660980f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 350.692001f) {
                                    votes[4] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #2
                        if (x[5] <= 591.114990f) {
                            if (x[5] <= 350.228409f) {
                                if (x[3] <= 150.061783f) {
                                    if (x[2] <= 14.007274f) {
                                        if (x[2] <= 11.072536f) {
                                            if (x[6] <= 81.945007f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.276204f) {
                                                if (x[1] <= 10.040066f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 59.642143f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[1] <= 10.166928f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 300.021881f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #3
                        if (x[4] <= 434.274185f) {
                            if (x[3] <= 430.076172f) {
                                if (x[5] <= 410.666618f) {
                                    if (x[3] <= 150.061783f) {
                                        if (x[1] <= 9.972322f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #4
                        if (x[6] <= 80.023026f) {
                            if (x[3] <= 480.630447f) {
                                if (x[3] <= 134.952354f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[5] <= 475.367615f) {
                                        if (x[4] <= 300.202171f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                if (x[0] <= 2.986139f) {
                                    if (x[4] <= 470.082397f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #5
                        if (x[6] <= 79.967918f) {
                            if (x[2] <= 34.348077f) {
                                votes[0] += 1;
                            } else {
                                if (x[1] <= 30.098400f) {
                                    if (x[4] <= 301.878929f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[3] <= 485.244736f) {
                                        if (x[4] <= 431.775620f) {
                                            if (x[2] <= 71.896078f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[5] <= 513.236893f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 65.565102f) {
                                            if (x[4] <= 443.510681f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #6
                        if (x[2] <= 59.276213f) {
                            if (x[2] <= 16.497922f) {
                                if (x[1] <= 10.005050f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[0] <= 1.804390f) {
                                    if (x[6] <= 78.064625f) {
                                        if (x[6] <= 65.359426f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[5] <= 114.383358f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[1] <= 21.328331f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[3] <= 256.125900f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 485.496170f) {
                                if (x[5] <= 586.685547f) {
                                    if (x[5] <= 220.381668f) {
                                        if (x[4] <= 300.054665f) {
                                            if (x[0] <= 1.933915f) {
                                                votes[2] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.980430f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[4] <= 434.438461f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                if (x[4] <= 450.866806f) {
                                    votes[5] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        }
                        // tree #7
                        if (x[5] <= 350.009399f) {
                            if (x[6] <= 79.952110f) {
                                if (x[5] <= 115.011372f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[0] <= 4.015783f) {
                                        if (x[1] <= 29.544714f) {
                                            if (x[2] <= 91.145489f) {
                                                if (x[6] <= 69.825436f) {
                                                    if (x[3] <= 295.974289f) {
                                                        if (x[2] <= 90.652245f) {
                                                            if (x[0] <= 2.552561f) {
                                                                votes[1] += 1;
                                                            } else {
                                                                votes[1] += 1;
                                                            }
                                                        } else {
                                                            votes[4] += 1;
                                                        }
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 288.062302f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[1] <= 115.380646f) {
                                if (x[1] <= 71.507835f) {
                                    if (x[3] <= 364.578262f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[3] <= 430.407150f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #8
                        if (x[4] <= 165.243629f) {
                            if (x[6] <= 80.023026f) {
                                if (x[3] <= 134.952354f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 590.000427f) {
                                if (x[3] <= 485.496170f) {
                                    if (x[1] <= 82.226044f) {
                                        if (x[4] <= 362.221802f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[3] <= 500.555054f) {
                                        if (x[4] <= 436.447327f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #9
                        if (x[0] <= 4.015783f) {
                            if (x[5] <= 589.884247f) {
                                if (x[1] <= 10.030890f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[6] <= 76.899887f) {
                                        if (x[3] <= 485.496170f) {
                                            if (x[5] <= 177.370430f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[1] <= 82.218838f) {
                                                    if (x[3] <= 249.014740f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        if (x[1] <= 20.006539f) {
                                                            votes[1] += 1;
                                                        } else {
                                                            if (x[2] <= 55.558470f) {
                                                                votes[4] += 1;
                                                            } else {
                                                                votes[4] += 1;
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 450.215195f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #10
                        if (x[3] <= 150.061783f) {
                            if (x[3] <= 119.612907f) {
                                if (x[3] <= 79.901222f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[2] <= 16.265736f) {
                                        if (x[4] <= 101.764034f) {
                                            if (x[4] <= 90.082672f) {
                                                if (x[1] <= 10.091436f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 81.220459f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 57.821379f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[6] <= 75.295109f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 165.243629f) {
                                votes[1] += 1;
                            } else {
                                if (x[5] <= 590.000427f) {
                                    if (x[5] <= 349.812164f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #11
                        if (x[0] <= 4.029171f) {
                            if (x[3] <= 151.167137f) {
                                if (x[6] <= 80.023026f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[3] <= 500.112289f) {
                                    if (x[2] <= 176.805771f) {
                                        if (x[5] <= 589.209686f) {
                                            if (x[2] <= 91.922100f) {
                                                if (x[6] <= 69.487762f) {
                                                    if (x[1] <= 28.186796f) {
                                                        if (x[5] <= 175.911522f) {
                                                            votes[1] += 1;
                                                        } else {
                                                            if (x[2] <= 89.756283f) {
                                                                votes[4] += 1;
                                                            } else {
                                                                votes[1] += 1;
                                                            }
                                                        }
                                                    } else {
                                                        if (x[3] <= 222.242584f) {
                                                            votes[1] += 1;
                                                        } else {
                                                            if (x[4] <= 357.242981f) {
                                                                votes[5] += 1;
                                                            } else {
                                                                votes[4] += 1;
                                                            }
                                                        }
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 249.169907f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[1] <= 26.650233f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        if (x[5] <= 359.940170f) {
                                                            if (x[5] <= 166.346802f) {
                                                                votes[1] += 1;
                                                            } else {
                                                                votes[4] += 1;
                                                            }
                                                        } else {
                                                            votes[5] += 1;
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 80.682476f) {
                                            if (x[5] <= 383.509186f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 430.731506f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #12
                        if (x[4] <= 165.487457f) {
                            if (x[0] <= 2.041264f) {
                                if (x[6] <= 79.952110f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[5] <= 350.347870f) {
                                votes[4] += 1;
                            } else {
                                if (x[5] <= 590.589508f) {
                                    votes[5] += 1;
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #13
                        if (x[6] <= 79.967918f) {
                            if (x[1] <= 30.007546f) {
                                if (x[0] <= 2.017305f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[3] <= 300.841660f) {
                                        if (x[5] <= 223.167976f) {
                                            if (x[4] <= 303.071114f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[4] <= 434.504379f) {
                                    if (x[0] <= 2.203372f) {
                                        if (x[0] <= 1.501495f) {
                                            votes[3] += 1;
                                        } else {
                                            if (x[0] <= 2.144733f) {
                                                if (x[2] <= 154.464226f) {
                                                    if (x[3] <= 430.625671f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 587.296906f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 449.996048f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #14
                        if (x[4] <= 165.210846f) {
                            if (x[6] <= 80.023026f) {
                                if (x[3] <= 134.952354f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 434.925797f) {
                                if (x[1] <= 115.333805f) {
                                    if (x[4] <= 215.117599f) {
                                        if (x[3] <= 430.895554f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 430.969513f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #15
                        if (x[5] <= 590.589508f) {
                            if (x[3] <= 149.966972f) {
                                if (x[6] <= 80.025349f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 62.486977f) {
                                    if (x[5] <= 349.549393f) {
                                        if (x[3] <= 299.522202f) {
                                            if (x[0] <= 3.958451f) {
                                                if (x[1] <= 29.012543f) {
                                                    if (x[5] <= 218.888931f) {
                                                        if (x[4] <= 308.293060f) {
                                                            votes[1] += 1;
                                                        } else {
                                                            votes[4] += 1;
                                                        }
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[6] <= 69.605003f) {
                                        if (x[3] <= 297.095566f) {
                                            if (x[0] <= 2.986074f) {
                                                if (x[4] <= 282.370636f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 65.154076f) {
                                                if (x[0] <= 3.047988f) {
                                                    if (x[4] <= 488.184647f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #16
                        if (x[2] <= 52.417210f) {
                            if (x[5] <= 109.957214f) {
                                if (x[1] <= 10.070013f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 76.258980f) {
                                    if (x[1] <= 21.837839f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[2] <= 249.338707f) {
                                if (x[6] <= 77.513119f) {
                                    if (x[4] <= 434.504379f) {
                                        if (x[5] <= 284.963120f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[1] <= 108.078625f) {
                                                if (x[5] <= 594.110596f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 580.416412f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[3] <= 384.184158f) {
                                    if (x[0] <= 2.742855f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[4] <= 448.076767f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        }
                        // tree #17
                        if (x[3] <= 150.061783f) {
                            if (x[6] <= 80.023026f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 165.210846f) {
                                votes[1] += 1;
                            } else {
                                if (x[4] <= 434.925797f) {
                                    if (x[0] <= 2.203902f) {
                                        if (x[5] <= 589.884247f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        }
                        // tree #18
                        if (x[5] <= 349.768402f) {
                            if (x[4] <= 299.836166f) {
                                if (x[3] <= 150.328133f) {
                                    if (x[6] <= 80.025349f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            if (x[1] <= 115.328869f) {
                                if (x[0] <= 1.502370f) {
                                    votes[3] += 1;
                                } else {
                                    if (x[3] <= 430.076172f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #19
                        if (x[3] <= 149.966972f) {
                            if (x[6] <= 80.023026f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 349.768402f) {
                                if (x[3] <= 299.232620f) {
                                    if (x[5] <= 220.937462f) {
                                        if (x[3] <= 259.361389f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[4] <= 303.038330f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                if (x[3] <= 430.385010f) {
                                    votes[3] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #20
                        if (x[5] <= 350.228409f) {
                            if (x[0] <= 2.000129f) {
                                if (x[6] <= 79.967918f) {
                                    if (x[0] <= 1.906752f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[0] <= 1.909566f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[0] <= 4.015175f) {
                                    if (x[4] <= 299.398048f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            if (x[1] <= 115.380646f) {
                                if (x[3] <= 430.076172f) {
                                    votes[3] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #21
                        if (x[4] <= 435.073303f) {
                            if (x[3] <= 430.287186f) {
                                if (x[5] <= 410.620415f) {
                                    if (x[3] <= 150.233322f) {
                                        if (x[6] <= 79.967918f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #22
                        if (x[2] <= 17.108321f) {
                            if (x[5] <= 110.934620f) {
                                if (x[1] <= 10.030890f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[6] <= 77.515442f) {
                                if (x[4] <= 165.680389f) {
                                    if (x[0] <= 2.034625f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[5] <= 590.589508f) {
                                        if (x[5] <= 349.549393f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #23
                        if (x[6] <= 80.023026f) {
                            if (x[4] <= 165.243629f) {
                                if (x[2] <= 34.696963f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[3] <= 485.180405f) {
                                    if (x[0] <= 2.201295f) {
                                        if (x[2] <= 123.076134f) {
                                            if (x[5] <= 359.900406f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[1] <= 53.170324f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 446.339691f) {
                                                if (x[2] <= 154.156593f) {
                                                    if (x[5] <= 516.840134f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 431.257660f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 374.969513f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 346.435974f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #24
                        if (x[6] <= 79.967918f) {
                            if (x[5] <= 590.589508f) {
                                if (x[4] <= 435.073303f) {
                                    if (x[2] <= 32.303262f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[4] <= 175.456635f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[3] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #25
                        if (x[4] <= 165.487457f) {
                            if (x[2] <= 66.925964f) {
                                if (x[6] <= 80.023026f) {
                                    if (x[5] <= 120.206985f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[2] <= 203.083191f) {
                                if (x[0] <= 2.089776f) {
                                    if (x[5] <= 591.796814f) {
                                        if (x[5] <= 347.552841f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    if (x[0] <= 2.986139f) {
                                        if (x[6] <= 64.550426f) {
                                            if (x[4] <= 434.438461f) {
                                                if (x[3] <= 425.205627f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[3] <= 480.884674f) {
                                    if (x[5] <= 473.059982f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    if (x[1] <= 80.444763f) {
                                        if (x[5] <= 360.945251f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        }
                        // tree #26
                        if (x[6] <= 80.023026f) {
                            if (x[3] <= 134.952354f) {
                                votes[0] += 1;
                            } else {
                                if (x[3] <= 480.871109f) {
                                    if (x[4] <= 165.243629f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[1] <= 78.011967f) {
                                            if (x[3] <= 249.813644f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[6] <= 30.215108f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[5] <= 507.174438f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 419.757889f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[6] <= 65.198349f) {
                                        if (x[5] <= 329.428391f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #27
                        if (x[6] <= 80.023026f) {
                            if (x[1] <= 30.007546f) {
                                if (x[2] <= 33.514665f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[5] <= 220.948601f) {
                                        if (x[4] <= 315.015747f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 590.635712f) {
                                    if (x[5] <= 350.257004f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #28
                        if (x[6] <= 79.956554f) {
                            if (x[0] <= 4.015175f) {
                                if (x[5] <= 116.218765f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[4] <= 434.274185f) {
                                        if (x[5] <= 589.884247f) {
                                            if (x[1] <= 29.854224f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #29
                        if (x[3] <= 150.061783f) {
                            if (x[3] <= 119.753139f) {
                                if (x[3] <= 79.876106f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[0] <= 1.798423f) {
                                        if (x[6] <= 80.023026f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 590.589508f) {
                                if (x[3] <= 480.350037f) {
                                    if (x[4] <= 300.054665f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[0] <= 3.036692f) {
                                        if (x[6] <= 65.565102f) {
                                            if (x[1] <= 27.597677f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[0] <= 2.542051f) {
                                                    if (x[3] <= 485.425842f) {
                                                        if (x[5] <= 328.621399f) {
                                                            votes[4] += 1;
                                                        } else {
                                                            votes[5] += 1;
                                                        }
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 2.548616f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        if (x[3] <= 484.774078f) {
                                                            votes[5] += 1;
                                                        } else {
                                                            votes[5] += 1;
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #30
                        if (x[6] <= 79.967918f) {
                            if (x[5] <= 115.039330f) {
                                votes[0] += 1;
                            } else {
                                if (x[4] <= 434.925797f) {
                                    if (x[3] <= 430.196869f) {
                                        if (x[4] <= 165.487457f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #31
                        if (x[5] <= 590.589508f) {
                            if (x[3] <= 149.966972f) {
                                if (x[3] <= 119.736927f) {
                                    if (x[2] <= 18.385629f) {
                                        if (x[1] <= 10.005050f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[2] <= 18.612583f) {
                                            votes[2] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[1] <= 30.007546f) {
                                    if (x[0] <= 4.015175f) {
                                        if (x[1] <= 21.093939f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[4] <= 301.980034f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[4] <= 434.925797f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #32
                        if (x[6] <= 80.023026f) {
                            if (x[2] <= 32.270358f) {
                                votes[0] += 1;
                            } else {
                                if (x[5] <= 350.009399f) {
                                    if (x[0] <= 4.026815f) {
                                        if (x[6] <= 70.884235f) {
                                            if (x[5] <= 179.061821f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[3] <= 240.702286f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[6] <= 64.992786f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        if (x[6] <= 65.294586f) {
                                                            votes[1] += 1;
                                                        } else {
                                                            votes[4] += 1;
                                                        }
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[3] <= 430.196869f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #33
                        if (x[5] <= 590.635712f) {
                            if (x[3] <= 150.328133f) {
                                if (x[5] <= 109.996807f) {
                                    if (x[2] <= 17.108321f) {
                                        if (x[6] <= 80.027470f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 76.191326f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[1] <= 10.315593f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 350.621140f) {
                                    if (x[3] <= 299.231918f) {
                                        if (x[4] <= 303.709122f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #34
                        if (x[4] <= 165.243629f) {
                            if (x[0] <= 2.018365f) {
                                if (x[6] <= 80.023026f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[5] <= 590.635712f) {
                                if (x[5] <= 349.768402f) {
                                    votes[4] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #35
                        if (x[6] <= 80.001194f) {
                            if (x[4] <= 165.243629f) {
                                if (x[0] <= 2.018365f) {
                                    if (x[4] <= 103.693253f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[1] <= 80.436203f) {
                                    if (x[3] <= 485.496170f) {
                                        if (x[5] <= 359.755280f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[1] <= 63.503017f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 442.826538f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 430.527847f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #36
                        if (x[6] <= 79.967918f) {
                            if (x[2] <= 33.380460f) {
                                votes[0] += 1;
                            } else {
                                if (x[5] <= 590.589508f) {
                                    if (x[5] <= 349.864273f) {
                                        if (x[3] <= 297.486023f) {
                                            if (x[4] <= 300.202171f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 17.758918f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[3] <= 298.486725f) {
                                                    if (x[2] <= 160.758804f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #37
                        if (x[3] <= 485.496170f) {
                            if (x[4] <= 165.243629f) {
                                if (x[2] <= 16.380763f) {
                                    if (x[6] <= 79.972363f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[3] <= 150.392204f) {
                                        if (x[1] <= 10.118457f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[4] <= 433.283279f) {
                                    if (x[3] <= 430.196869f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            if (x[0] <= 3.043427f) {
                                if (x[4] <= 444.223907f) {
                                    votes[5] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #38
                        if (x[3] <= 150.244156f) {
                            if (x[2] <= 16.363569f) {
                                if (x[3] <= 121.876453f) {
                                    if (x[1] <= 9.972322f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[2] <= 17.258071f) {
                                    if (x[6] <= 80.052422f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[1] <= 9.927729f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 485.180405f) {
                                if (x[0] <= 2.204812f) {
                                    if (x[2] <= 93.624676f) {
                                        if (x[4] <= 298.854847f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 79.910065f) {
                                            if (x[2] <= 140.438316f) {
                                                if (x[1] <= 67.208385f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 407.231461f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 430.753662f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 29.831379f) {
                                        if (x[0] <= 4.028563f) {
                                            if (x[6] <= 66.432541f) {
                                                if (x[3] <= 259.840591f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[4] <= 285.137657f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 68.894329f) {
                                                    if (x[0] <= 2.608537f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 480.540131f) {
                                            if (x[4] <= 276.524693f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 343.944138f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[5] <= 346.899567f) {
                                    votes[4] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #39
                        if (x[6] <= 79.970242f) {
                            if (x[2] <= 34.130006f) {
                                votes[0] += 1;
                            } else {
                                if (x[1] <= 30.098400f) {
                                    if (x[0] <= 3.697832f) {
                                        if (x[3] <= 259.840591f) {
                                            if (x[4] <= 409.544540f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 64.038189f) {
                                                if (x[4] <= 288.895195f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 3.038814f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[3] <= 333.063293f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 326.834473f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 590.635712f) {
                                        if (x[4] <= 435.073303f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #40
                        if (x[6] <= 80.023026f) {
                            if (x[4] <= 434.504379f) {
                                if (x[5] <= 590.000427f) {
                                    if (x[2] <= 32.437467f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[1] <= 30.098400f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #41
                        if (x[2] <= 59.276213f) {
                            if (x[1] <= 9.930114f) {
                                if (x[3] <= 135.282776f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[5] <= 161.642754f) {
                                    if (x[2] <= 49.959215f) {
                                        votes[2] += 1;
                                    } else {
                                        if (x[3] <= 162.893959f) {
                                            votes[2] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[1] <= 29.410092f) {
                                        if (x[4] <= 301.200279f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[5] <= 591.114990f) {
                                if (x[1] <= 29.895664f) {
                                    if (x[5] <= 220.743767f) {
                                        if (x[4] <= 328.270470f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[1] <= 80.010426f) {
                                        if (x[4] <= 433.528427f) {
                                            if (x[6] <= 72.881638f) {
                                                if (x[3] <= 348.702278f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #42
                        if (x[5] <= 590.589508f) {
                            if (x[5] <= 349.768402f) {
                                if (x[0] <= 1.999059f) {
                                    if (x[1] <= 10.030890f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[6] <= 74.162880f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 217.264435f) {
                                        if (x[0] <= 3.975687f) {
                                            if (x[4] <= 299.811157f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 204.158928f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[2] <= 97.880909f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 4.027761f) {
                                            if (x[1] <= 29.724933f) {
                                                if (x[6] <= 71.023674f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #43
                        if (x[5] <= 590.589508f) {
                            if (x[4] <= 434.274185f) {
                                if (x[6] <= 79.970242f) {
                                    if (x[3] <= 134.940826f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[5] <= 285.481209f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #44
                        if (x[4] <= 165.243629f) {
                            if (x[0] <= 2.041219f) {
                                if (x[6] <= 80.023026f) {
                                    if (x[1] <= 19.045394f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[5] <= 590.635712f) {
                                if (x[3] <= 480.453781f) {
                                    votes[4] += 1;
                                } else {
                                    if (x[4] <= 442.716034f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #45
                        if (x[6] <= 80.027470f) {
                            if (x[4] <= 165.243629f) {
                                if (x[2] <= 33.648479f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[3] <= 480.453781f) {
                                    if (x[1] <= 78.011967f) {
                                        if (x[4] <= 419.275589f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 438.335953f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 499.984863f) {
                                        if (x[0] <= 2.973099f) {
                                            if (x[5] <= 346.354538f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #46
                        if (x[5] <= 590.635712f) {
                            if (x[0] <= 4.015783f) {
                                if (x[6] <= 80.025349f) {
                                    if (x[0] <= 1.998520f) {
                                        if (x[2] <= 35.576346f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[6] <= 66.611240f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 230.510300f) {
                                            if (x[4] <= 433.393402f) {
                                                if (x[4] <= 175.363861f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 459.768524f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #47
                        if (x[6] <= 80.025349f) {
                            if (x[1] <= 30.007546f) {
                                if (x[5] <= 114.968979f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[2] <= 107.781139f) {
                                        if (x[5] <= 220.890518f) {
                                            if (x[3] <= 300.646698f) {
                                                if (x[4] <= 302.827606f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 590.589508f) {
                                    if (x[3] <= 480.540131f) {
                                        votes[4] += 1;
                                    } else {
                                        if (x[6] <= 66.969334f) {
                                            if (x[0] <= 2.986139f) {
                                                if (x[3] <= 499.984863f) {
                                                    if (x[2] <= 100.726398f) {
                                                        if (x[0] <= 1.934641f) {
                                                            votes[5] += 1;
                                                        } else {
                                                            votes[4] += 1;
                                                        }
                                                    } else {
                                                        if (x[1] <= 74.683220f) {
                                                            if (x[1] <= 61.871660f) {
                                                                votes[5] += 1;
                                                            } else {
                                                                votes[4] += 1;
                                                            }
                                                        } else {
                                                            votes[5] += 1;
                                                        }
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #48
                        if (x[5] <= 590.000427f) {
                            if (x[3] <= 150.061783f) {
                                if (x[1] <= 10.070013f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 349.768402f) {
                                    if (x[4] <= 300.054665f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #49
                        if (x[6] <= 80.027470f) {
                            if (x[3] <= 136.002293f) {
                                votes[0] += 1;
                            } else {
                                if (x[4] <= 165.243629f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[4] <= 435.073303f) {
                                        if (x[2] <= 194.934631f) {
                                            if (x[5] <= 591.493256f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 430.731506f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #50
                        if (x[4] <= 165.680389f) {
                            if (x[5] <= 110.027565f) {
                                if (x[2] <= 18.654282f) {
                                    if (x[6] <= 82.079300f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[0] <= 1.852105f) {
                                    votes[2] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            if (x[2] <= 224.848061f) {
                                if (x[0] <= 2.002916f) {
                                    if (x[5] <= 590.787994f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    if (x[5] <= 350.128860f) {
                                        votes[4] += 1;
                                    } else {
                                        if (x[5] <= 605.317871f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[1] <= 115.878571f) {
                                    if (x[1] <= 80.444763f) {
                                        votes[4] += 1;
                                    } else {
                                        if (x[0] <= 2.037786f) {
                                            votes[3] += 1;
                                        } else {
                                            if (x[1] <= 113.683887f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[4] <= 388.506760f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #51
                        if (x[4] <= 434.925797f) {
                            if (x[4] <= 165.487457f) {
                                if (x[6] <= 80.027470f) {
                                    if (x[1] <= 9.930114f) {
                                        if (x[1] <= 5.122669f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[3] <= 135.282776f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 98.801582f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[2] <= 135.977570f) {
                                    if (x[3] <= 429.397171f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[5] <= 590.000427f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #52
                        if (x[2] <= 59.255226f) {
                            if (x[5] <= 110.027565f) {
                                if (x[3] <= 121.603683f) {
                                    if (x[4] <= 100.181698f) {
                                        if (x[1] <= 10.142477f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[2] <= 50.015636f) {
                                    if (x[0] <= 1.982827f) {
                                        votes[2] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[3] <= 154.690231f) {
                                        votes[2] += 1;
                                    } else {
                                        if (x[0] <= 1.898592f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[3] <= 337.772537f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 480.453781f) {
                                if (x[2] <= 249.338707f) {
                                    if (x[6] <= 64.261955f) {
                                        if (x[4] <= 425.586304f) {
                                            if (x[4] <= 165.210846f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 31.169939f) {
                                            if (x[3] <= 289.656738f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[5] <= 199.666046f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[4] <= 292.989037f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 353.276566f) {
                                                if (x[5] <= 412.775574f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 2.743613f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[4] <= 450.866806f) {
                                    votes[5] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        }
                        // tree #53
                        if (x[5] <= 588.859497f) {
                            if (x[6] <= 80.023026f) {
                                if (x[4] <= 434.925797f) {
                                    if (x[4] <= 176.413635f) {
                                        if (x[2] <= 34.419509f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #54
                        if (x[3] <= 150.061783f) {
                            if (x[1] <= 9.970546f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[0] <= 4.027761f) {
                                if (x[5] <= 590.589508f) {
                                    if (x[5] <= 349.404266f) {
                                        if (x[6] <= 70.926872f) {
                                            if (x[4] <= 299.811157f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        }
                        // tree #55
                        if (x[4] <= 434.651886f) {
                            if (x[2] <= 17.258071f) {
                                if (x[5] <= 114.257835f) {
                                    if (x[4] <= 100.726727f) {
                                        if (x[3] <= 121.801430f) {
                                            if (x[1] <= 11.443537f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 590.589508f) {
                                    if (x[4] <= 175.456635f) {
                                        if (x[6] <= 77.513119f) {
                                            if (x[3] <= 133.844185f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #56
                        if (x[4] <= 434.925797f) {
                            if (x[0] <= 3.014515f) {
                                if (x[3] <= 430.625671f) {
                                    if (x[4] <= 157.266968f) {
                                        if (x[6] <= 80.023026f) {
                                            if (x[2] <= 33.648479f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #57
                        if (x[4] <= 434.504379f) {
                            if (x[2] <= 69.165989f) {
                                if (x[1] <= 10.005050f) {
                                    if (x[3] <= 135.271248f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[6] <= 76.555058f) {
                                        if (x[2] <= 59.409485f) {
                                            if (x[3] <= 378.370789f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 31.712014f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            } else {
                                if (x[1] <= 30.570152f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[1] <= 115.333805f) {
                                        if (x[4] <= 202.026947f) {
                                            if (x[6] <= 47.342848f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.536138f) {
                                                if (x[5] <= 588.875610f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 593.869263f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #58
                        if (x[3] <= 150.392204f) {
                            if (x[2] <= 17.108321f) {
                                if (x[1] <= 10.005050f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[3] <= 76.166523f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[2] <= 18.106862f) {
                                        if (x[1] <= 10.612066f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[2] <= 251.629013f) {
                                if (x[3] <= 485.572220f) {
                                    if (x[3] <= 299.176636f) {
                                        if (x[4] <= 165.680389f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[1] <= 71.388771f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[4] <= 428.118362f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 380.594116f) {
                                            if (x[5] <= 476.271362f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 433.283279f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 443.802490f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 586.639343f) {
                                    if (x[4] <= 447.088791f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #59
                        if (x[6] <= 80.057503f) {
                            if (x[1] <= 30.007546f) {
                                if (x[2] <= 34.527080f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[5] <= 220.743767f) {
                                        if (x[3] <= 300.841660f) {
                                            if (x[6] <= 65.342762f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[0] <= 2.991052f) {
                                                    if (x[4] <= 297.821953f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[0] <= 2.201295f) {
                                    if (x[5] <= 589.884247f) {
                                        if (x[3] <= 479.881546f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[6] <= 66.383713f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    if (x[0] <= 2.984375f) {
                                        if (x[5] <= 350.212830f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #60
                        if (x[3] <= 486.175674f) {
                            if (x[3] <= 151.072327f) {
                                if (x[1] <= 10.005050f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 579.512665f) {
                                    if (x[1] <= 30.007546f) {
                                        if (x[4] <= 301.635422f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 433.283279f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            if (x[3] <= 500.112289f) {
                                if (x[4] <= 440.222778f) {
                                    votes[5] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[5] += 1;
                            }
                        }
                        // tree #61
                        if (x[5] <= 590.635712f) {
                            if (x[5] <= 349.549393f) {
                                if (x[4] <= 299.836166f) {
                                    if (x[2] <= 59.320545f) {
                                        if (x[1] <= 9.921300f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[6] <= 76.228027f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 32.259645f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #62
                        if (x[3] <= 150.061783f) {
                            if (x[3] <= 118.539223f) {
                                if (x[4] <= 100.163040f) {
                                    if (x[3] <= 79.953457f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[6] <= 80.056301f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[1] <= 7.784754f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[0] <= 4.015783f) {
                                if (x[4] <= 434.504379f) {
                                    if (x[1] <= 114.541119f) {
                                        if (x[3] <= 430.294693f) {
                                            if (x[5] <= 412.359825f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        }
                        // tree #63
                        if (x[6] <= 80.023026f) {
                            if (x[5] <= 591.114990f) {
                                if (x[5] <= 114.968979f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[4] <= 175.456635f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[5] <= 349.768402f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #64
                        if (x[5] <= 349.404266f) {
                            if (x[2] <= 59.257116f) {
                                if (x[6] <= 80.025349f) {
                                    if (x[3] <= 135.227360f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[1] <= 21.563130f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[6] <= 66.984634f) {
                                                if (x[4] <= 297.660904f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[3] <= 292.442032f) {
                                    if (x[0] <= 3.259407f) {
                                        if (x[4] <= 297.821953f) {
                                            if (x[1] <= 31.310088f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 3.945284f) {
                                            if (x[4] <= 311.974152f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 179.877785f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[1] <= 17.128312f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[0] <= 6.096131f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 430.829330f) {
                                votes[3] += 1;
                            } else {
                                votes[5] += 1;
                            }
                        }
                        // tree #65
                        if (x[3] <= 149.930359f) {
                            if (x[6] <= 80.023026f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 590.589508f) {
                                if (x[5] <= 349.812164f) {
                                    if (x[1] <= 30.007546f) {
                                        if (x[4] <= 301.846146f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #66
                        if (x[5] <= 350.228409f) {
                            if (x[3] <= 150.328133f) {
                                if (x[4] <= 99.739082f) {
                                    if (x[2] <= 16.438725f) {
                                        if (x[2] <= 13.467478f) {
                                            if (x[1] <= 9.972322f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 107.138695f) {
                                                if (x[6] <= 78.717091f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.803613f) {
                                            if (x[1] <= 10.125494f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 39.986431f) {
                                    votes[4] += 1;
                                } else {
                                    if (x[4] <= 299.983673f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[4] <= 391.421753f) {
                                if (x[5] <= 590.000427f) {
                                    votes[5] += 1;
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                if (x[5] <= 643.073334f) {
                                    votes[5] += 1;
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #67
                        if (x[4] <= 165.461891f) {
                            if (x[0] <= 2.018365f) {
                                if (x[3] <= 119.748455f) {
                                    if (x[1] <= 9.972322f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[5] <= 160.651428f) {
                                        votes[2] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[4] <= 434.504379f) {
                                if (x[1] <= 115.395363f) {
                                    if (x[5] <= 593.280182f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #68
                        if (x[5] <= 590.589508f) {
                            if (x[6] <= 80.025349f) {
                                if (x[4] <= 435.073303f) {
                                    if (x[1] <= 30.127149f) {
                                        if (x[0] <= 2.018365f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #69
                        if (x[6] <= 80.025349f) {
                            if (x[2] <= 33.514665f) {
                                votes[0] += 1;
                            } else {
                                if (x[4] <= 165.243629f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[4] <= 435.073303f) {
                                        if (x[3] <= 430.625671f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #70
                        if (x[6] <= 80.025349f) {
                            if (x[2] <= 34.382026f) {
                                votes[0] += 1;
                            } else {
                                if (x[1] <= 29.816521f) {
                                    if (x[3] <= 296.886002f) {
                                        if (x[1] <= 21.135375f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[1] <= 21.218697f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[2] <= 62.407173f) {
                                                    if (x[0] <= 2.386542f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 292.947372f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 5.228941f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 484.484299f) {
                                        if (x[5] <= 579.512665f) {
                                            if (x[3] <= 480.871109f) {
                                                if (x[3] <= 232.839630f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 81.564148f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 345.975967f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #71
                        if (x[2] <= 16.354816f) {
                            if (x[5] <= 115.271648f) {
                                if (x[6] <= 81.889900f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 434.421692f) {
                                if (x[3] <= 150.061783f) {
                                    if (x[6] <= 79.723644f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[4] <= 165.680389f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[0] <= 2.203902f) {
                                            if (x[3] <= 430.124771f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #72
                        if (x[3] <= 150.196709f) {
                            if (x[2] <= 14.124006f) {
                                if (x[4] <= 102.761581f) {
                                    if (x[3] <= 107.596115f) {
                                        if (x[1] <= 10.037285f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 132.362495f) {
                                            if (x[6] <= 84.794189f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[1] <= 10.125494f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[4] <= 165.243629f) {
                                votes[1] += 1;
                            } else {
                                if (x[3] <= 480.630447f) {
                                    if (x[4] <= 424.578629f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[4] <= 444.223907f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        }
                        // tree #73
                        if (x[6] <= 80.023026f) {
                            if (x[4] <= 434.925797f) {
                                if (x[4] <= 165.454674f) {
                                    if (x[0] <= 2.041264f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[3] <= 430.294693f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #74
                        if (x[2] <= 17.117041f) {
                            if (x[1] <= 10.030890f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 165.243629f) {
                                if (x[1] <= 30.034467f) {
                                    if (x[3] <= 149.966972f) {
                                        if (x[0] <= 1.876050f) {
                                            votes[2] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[0] <= 2.201295f) {
                                    if (x[5] <= 589.339203f) {
                                        if (x[0] <= 2.002916f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[4] <= 435.787476f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    if (x[4] <= 436.080978f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        }
                        // tree #75
                        if (x[6] <= 80.023026f) {
                            if (x[5] <= 590.000427f) {
                                if (x[2] <= 32.303262f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[3] <= 485.572220f) {
                                        if (x[0] <= 4.015783f) {
                                            if (x[2] <= 94.137730f) {
                                                if (x[4] <= 328.559074f) {
                                                    if (x[0] <= 1.751148f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 375.223145f) {
                                                    if (x[6] <= 71.550377f) {
                                                        if (x[2] <= 106.660461f) {
                                                            if (x[3] <= 278.805145f) {
                                                                votes[1] += 1;
                                                            } else {
                                                                votes[4] += 1;
                                                            }
                                                        } else {
                                                            votes[4] += 1;
                                                        }
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 66.978630f) {
                                            if (x[3] <= 499.984863f) {
                                                if (x[5] <= 346.112518f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #76
                        if (x[5] <= 349.404266f) {
                            if (x[4] <= 300.054665f) {
                                if (x[5] <= 109.996807f) {
                                    if (x[6] <= 79.769810f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.852105f) {
                                        votes[2] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            if (x[2] <= 193.121628f) {
                                if (x[3] <= 430.385010f) {
                                    votes[3] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                if (x[2] <= 327.989929f) {
                                    if (x[4] <= 203.996216f) {
                                        votes[3] += 1;
                                    } else {
                                        if (x[5] <= 585.781433f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                } else {
                                    if (x[1] <= 133.825161f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        }
                        // tree #77
                        if (x[3] <= 150.061783f) {
                            if (x[6] <= 80.056301f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 350.228409f) {
                                if (x[4] <= 300.054665f) {
                                    votes[1] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                if (x[3] <= 430.385010f) {
                                    votes[3] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #78
                        if (x[0] <= 4.028563f) {
                            if (x[4] <= 435.073303f) {
                                if (x[3] <= 151.167137f) {
                                    if (x[6] <= 80.023026f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[5] <= 591.493256f) {
                                        if (x[1] <= 29.920556f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #79
                        if (x[5] <= 349.768402f) {
                            if (x[3] <= 149.966972f) {
                                if (x[3] <= 119.748455f) {
                                    if (x[2] <= 18.612583f) {
                                        if (x[0] <= 1.289533f) {
                                            if (x[1] <= 9.972322f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 99.363663f) {
                                                if (x[1] <= 10.182940f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 13.815006f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[4] <= 300.021881f) {
                                    votes[1] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            if (x[1] <= 115.333805f) {
                                if (x[1] <= 75.722210f) {
                                    if (x[5] <= 597.103851f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    if (x[5] <= 592.159332f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #80
                        if (x[5] <= 590.635712f) {
                            if (x[5] <= 350.228409f) {
                                if (x[4] <= 300.054665f) {
                                    if (x[3] <= 150.061783f) {
                                        if (x[1] <= 10.005050f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            votes[3] += 1;
                        }
                        // tree #81
                        if (x[2] <= 52.450365f) {
                            if (x[5] <= 109.957214f) {
                                if (x[1] <= 10.142477f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 76.228027f) {
                                    if (x[0] <= 2.184833f) {
                                        if (x[6] <= 56.380346f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[5] <= 590.589508f) {
                                if (x[0] <= 4.015783f) {
                                    if (x[4] <= 436.080978f) {
                                        if (x[6] <= 65.525864f) {
                                            if (x[4] <= 175.213127f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 76.899887f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #82
                        if (x[4] <= 165.487457f) {
                            if (x[1] <= 9.896363f) {
                                if (x[0] <= 3.793188f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[0] <= 1.852882f) {
                                    votes[2] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            if (x[1] <= 79.986107f) {
                                if (x[5] <= 350.327866f) {
                                    votes[4] += 1;
                                } else {
                                    if (x[5] <= 597.103851f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                if (x[4] <= 399.127319f) {
                                    if (x[0] <= 2.212076f) {
                                        if (x[2] <= 234.162529f) {
                                            if (x[3] <= 430.407150f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 536.968216f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #83
                        if (x[3] <= 149.966972f) {
                            if (x[6] <= 80.025349f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 434.651886f) {
                                if (x[3] <= 430.385010f) {
                                    if (x[1] <= 50.745939f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #84
                        if (x[4] <= 165.487457f) {
                            if (x[0] <= 2.041219f) {
                                if (x[6] <= 80.023026f) {
                                    if (x[5] <= 136.114586f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[0] <= 2.113593f) {
                                if (x[4] <= 455.497665f) {
                                    if (x[0] <= 1.501495f) {
                                        votes[3] += 1;
                                    } else {
                                        if (x[3] <= 431.355484f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                if (x[4] <= 434.925797f) {
                                    if (x[2] <= 347.548950f) {
                                        if (x[4] <= 197.908676f) {
                                            votes[3] += 1;
                                        } else {
                                            if (x[3] <= 421.804932f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        }
                        // tree #85
                        if (x[3] <= 150.061783f) {
                            if (x[5] <= 109.691174f) {
                                if (x[6] <= 80.027470f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[1] <= 9.353239f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[1] <= 29.981670f) {
                                if (x[0] <= 4.015175f) {
                                    if (x[4] <= 301.635422f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[5] <= 590.589508f) {
                                    if (x[4] <= 434.925797f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #86
                        if (x[3] <= 150.061783f) {
                            if (x[6] <= 80.023026f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 434.651886f) {
                                if (x[3] <= 430.294693f) {
                                    if (x[5] <= 410.666618f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #87
                        if (x[6] <= 80.027470f) {
                            if (x[5] <= 589.292999f) {
                                if (x[4] <= 434.925797f) {
                                    if (x[5] <= 285.021202f) {
                                        if (x[5] <= 114.967396f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[3] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #88
                        if (x[5] <= 350.009399f) {
                            if (x[3] <= 150.061783f) {
                                if (x[6] <= 79.972363f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[4] <= 302.845963f) {
                                    votes[1] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            if (x[5] <= 592.215027f) {
                                votes[5] += 1;
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #89
                        if (x[4] <= 165.243629f) {
                            if (x[2] <= 63.103262f) {
                                if (x[1] <= 10.005050f) {
                                    if (x[3] <= 135.282776f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.852882f) {
                                        votes[2] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[3] <= 148.010559f) {
                                    votes[2] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            if (x[0] <= 2.071350f) {
                                if (x[1] <= 74.587063f) {
                                    if (x[5] <= 350.204895f) {
                                        votes[4] += 1;
                                    } else {
                                        if (x[4] <= 235.141708f) {
                                            if (x[5] <= 581.290253f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 70.985912f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[5] <= 640.944031f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 115.333805f) {
                                        if (x[0] <= 1.520381f) {
                                            votes[3] += 1;
                                        } else {
                                            if (x[3] <= 430.625671f) {
                                                if (x[4] <= 531.396683f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                if (x[3] <= 495.224762f) {
                                    if (x[5] <= 375.442154f) {
                                        votes[4] += 1;
                                    } else {
                                        if (x[0] <= 2.273000f) {
                                            if (x[1] <= 78.555573f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    if (x[4] <= 450.215195f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        }
                        // tree #90
                        if (x[5] <= 350.009399f) {
                            if (x[6] <= 80.023026f) {
                                if (x[3] <= 134.952354f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[0] <= 4.013654f) {
                                        if (x[5] <= 179.818718f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[4] <= 297.733864f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[3] <= 430.287186f) {
                                votes[3] += 1;
                            } else {
                                votes[5] += 1;
                            }
                        }
                        // tree #91
                        if (x[5] <= 349.768402f) {
                            if (x[6] <= 79.952110f) {
                                if (x[2] <= 34.348077f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[4] <= 300.021881f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[2] <= 129.894562f) {
                                if (x[1] <= 70.406902f) {
                                    votes[5] += 1;
                                } else {
                                    if (x[0] <= 1.496674f) {
                                        votes[3] += 1;
                                    } else {
                                        if (x[3] <= 444.857346f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 2.203372f) {
                                    if (x[2] <= 224.848061f) {
                                        if (x[5] <= 588.154449f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 438.446838f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #92
                        if (x[5] <= 350.621140f) {
                            if (x[1] <= 9.907994f) {
                                if (x[3] <= 135.271248f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[6] <= 77.517563f) {
                                    if (x[0] <= 4.029171f) {
                                        if (x[1] <= 29.724933f) {
                                            if (x[3] <= 292.947372f) {
                                                if (x[3] <= 111.224632f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[5] <= 233.043938f) {
                                                        if (x[4] <= 302.021339f) {
                                                            votes[1] += 1;
                                                        } else {
                                                            votes[4] += 1;
                                                        }
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 64.943836f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[2] <= 73.043034f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[5] <= 590.904175f) {
                                votes[5] += 1;
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #93
                        if (x[3] <= 150.328133f) {
                            if (x[6] <= 80.001194f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[0] <= 4.015175f) {
                                if (x[4] <= 434.925797f) {
                                    if (x[0] <= 2.203902f) {
                                        if (x[4] <= 399.255707f) {
                                            if (x[1] <= 76.857155f) {
                                                if (x[1] <= 69.962372f) {
                                                    if (x[6] <= 66.450787f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 72.081005f) {
                                                        if (x[3] <= 567.279297f) {
                                                            votes[3] += 1;
                                                        } else {
                                                            votes[5] += 1;
                                                        }
                                                    } else {
                                                        if (x[0] <= 1.514710f) {
                                                            votes[3] += 1;
                                                        } else {
                                                            if (x[3] <= 421.662582f) {
                                                                votes[3] += 1;
                                                            } else {
                                                                votes[5] += 1;
                                                            }
                                                        }
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 430.527847f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 175.757019f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        }
                        // tree #94
                        if (x[4] <= 436.080978f) {
                            if (x[3] <= 430.078842f) {
                                if (x[0] <= 2.364383f) {
                                    if (x[1] <= 55.044907f) {
                                        if (x[2] <= 13.978629f) {
                                            if (x[5] <= 120.123917f) {
                                                if (x[3] <= 128.865948f) {
                                                    if (x[0] <= 1.136712f) {
                                                        if (x[6] <= 84.330284f) {
                                                            votes[0] += 1;
                                                        } else {
                                                            votes[2] += 1;
                                                        }
                                                    } else {
                                                        if (x[6] <= 88.760471f) {
                                                            votes[0] += 1;
                                                        } else {
                                                            votes[2] += 1;
                                                        }
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.783117f) {
                                                if (x[4] <= 57.693644f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[5] <= 78.992233f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        if (x[3] <= 80.065285f) {
                                                            votes[0] += 1;
                                                        } else {
                                                            if (x[1] <= 10.118457f) {
                                                                votes[0] += 1;
                                                            } else {
                                                                votes[2] += 1;
                                                            }
                                                        }
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 17.304798f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[0] <= 1.852882f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #95
                        if (x[3] <= 150.061783f) {
                            if (x[5] <= 109.836250f) {
                                if (x[5] <= 80.229500f) {
                                    if (x[1] <= 21.935456f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[1] <= 9.989348f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            } else {
                                if (x[2] <= 9.678390f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[1] <= 30.098400f) {
                                if (x[3] <= 300.785797f) {
                                    if (x[3] <= 293.502472f) {
                                        if (x[4] <= 308.536568f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 337.087654f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                if (x[5] <= 590.589508f) {
                                    if (x[4] <= 434.925797f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #96
                        if (x[4] <= 436.080978f) {
                            if (x[3] <= 150.260780f) {
                                if (x[6] <= 79.647984f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 590.589508f) {
                                    if (x[0] <= 3.014515f) {
                                        if (x[6] <= 65.856823f) {
                                            if (x[1] <= 29.347229f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #97
                        if (x[6] <= 80.023026f) {
                            if (x[3] <= 480.540131f) {
                                if (x[4] <= 165.243629f) {
                                    if (x[2] <= 34.419509f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[4] <= 424.431122f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[4] <= 444.223907f) {
                                    votes[5] += 1;
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #98
                        if (x[6] <= 80.023026f) {
                            if (x[1] <= 30.007546f) {
                                if (x[1] <= 9.984142f) {
                                    if (x[0] <= 3.913165f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[3] <= 300.646118f) {
                                        if (x[5] <= 220.948601f) {
                                            if (x[0] <= 2.986074f) {
                                                if (x[4] <= 297.821953f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[4] <= 434.274185f) {
                                    if (x[4] <= 399.187988f) {
                                        if (x[5] <= 590.635712f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #99
                        if (x[4] <= 165.243629f) {
                            if (x[1] <= 10.005050f) {
                                if (x[4] <= 99.959415f) {
                                    if (x[0] <= 3.793142f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[0] <= 1.850060f) {
                                    votes[2] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            if (x[5] <= 590.589508f) {
                                if (x[0] <= 2.981985f) {
                                    if (x[0] <= 2.003083f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[2] <= 217.094528f) {
                                            if (x[3] <= 485.501892f) {
                                                if (x[0] <= 2.836410f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[3] <= 479.729767f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 468.550003f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 378.124786f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 306.230881f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #100
                        if (x[6] <= 80.023026f) {
                            if (x[5] <= 115.039330f) {
                                votes[0] += 1;
                            } else {
                                if (x[5] <= 349.289230f) {
                                    if (x[1] <= 30.118914f) {
                                        if (x[4] <= 301.878929f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[5] <= 590.589508f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #101
                        if (x[3] <= 150.061783f) {
                            if (x[6] <= 80.023026f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[1] <= 29.895664f) {
                                if (x[5] <= 220.627708f) {
                                    if (x[0] <= 4.018945f) {
                                        if (x[3] <= 302.658966f) {
                                            if (x[4] <= 409.360184f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            } else {
                                if (x[1] <= 115.333805f) {
                                    if (x[4] <= 434.274185f) {
                                        if (x[3] <= 430.385010f) {
                                            if (x[0] <= 4.045286f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        }
                        // tree #102
                        if (x[6] <= 79.967918f) {
                            if (x[2] <= 32.270358f) {
                                votes[0] += 1;
                            } else {
                                if (x[4] <= 165.243629f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[4] <= 434.925797f) {
                                        if (x[5] <= 590.000427f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #103
                        if (x[5] <= 350.228409f) {
                            if (x[1] <= 10.005050f) {
                                if (x[3] <= 137.748909f) {
                                    votes[0] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[2] <= 63.757248f) {
                                    if (x[3] <= 154.937660f) {
                                        votes[2] += 1;
                                    } else {
                                        if (x[1] <= 19.836340f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[5] <= 179.152855f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[5] <= 213.948982f) {
                                                    if (x[5] <= 206.736809f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 289.593811f) {
                                        if (x[3] <= 252.254570f) {
                                            if (x[1] <= 31.635565f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[5] <= 239.885849f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 3.962353f) {
                                                if (x[5] <= 159.462982f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[1] <= 30.268810f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 292.461601f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[5] <= 590.589508f) {
                                votes[5] += 1;
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #104
                        if (x[5] <= 349.768402f) {
                            if (x[3] <= 151.167137f) {
                                if (x[1] <= 10.070013f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[0] <= 4.015175f) {
                                    if (x[5] <= 179.818718f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[4] <= 297.586357f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            if (x[5] <= 590.589508f) {
                                votes[5] += 1;
                            } else {
                                votes[3] += 1;
                            }
                        }
                        // tree #105
                        if (x[6] <= 79.954433f) {
                            if (x[5] <= 590.589508f) {
                                if (x[3] <= 134.952354f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[4] <= 175.691597f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[0] <= 2.985272f) {
                                            if (x[5] <= 349.352158f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[3] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #106
                        if (x[2] <= 63.779993f) {
                            if (x[5] <= 109.996807f) {
                                if (x[2] <= 18.658756f) {
                                    if (x[2] <= 13.489220f) {
                                        if (x[6] <= 81.889900f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 10.125494f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[0] <= 1.796878f) {
                                    if (x[4] <= 162.474388f) {
                                        votes[2] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[4] <= 264.846519f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[5] <= 367.239075f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 485.180405f) {
                                if (x[5] <= 557.289490f) {
                                    if (x[3] <= 299.793884f) {
                                        if (x[3] <= 252.254570f) {
                                            if (x[0] <= 2.112313f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[4] <= 392.991753f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 299.828606f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 85.121716f) {
                                            if (x[4] <= 435.087311f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                if (x[0] <= 2.988322f) {
                                    if (x[5] <= 345.188919f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        }
                        // tree #107
                        if (x[4] <= 434.212570f) {
                            if (x[3] <= 149.930359f) {
                                if (x[6] <= 80.023026f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 285.021202f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[1] <= 115.380646f) {
                                        if (x[3] <= 429.397171f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #108
                        if (x[2] <= 63.369152f) {
                            if (x[5] <= 109.841057f) {
                                if (x[6] <= 79.986023f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[0] <= 1.914106f) {
                                    if (x[4] <= 163.469017f) {
                                        if (x[2] <= 9.429225f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[5] <= 181.503258f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[3] <= 296.030472f) {
                                            if (x[1] <= 21.000139f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[4] <= 292.150043f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 577.818359f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[4] <= 434.651886f) {
                                if (x[3] <= 430.078842f) {
                                    if (x[5] <= 410.620415f) {
                                        if (x[5] <= 117.059772f) {
                                            votes[2] += 1;
                                        } else {
                                            if (x[6] <= 79.274879f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #109
                        if (x[6] <= 79.952110f) {
                            if (x[4] <= 436.942535f) {
                                if (x[1] <= 30.072524f) {
                                    if (x[3] <= 135.218704f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[3] <= 430.294693f) {
                                        votes[3] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #110
                        if (x[4] <= 165.243629f) {
                            if (x[5] <= 109.926456f) {
                                if (x[6] <= 79.972363f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 77.485107f) {
                                    votes[1] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[4] <= 434.504379f) {
                                if (x[3] <= 430.969513f) {
                                    votes[3] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #111
                        if (x[2] <= 63.103262f) {
                            if (x[6] <= 80.025349f) {
                                if (x[2] <= 34.348077f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[0] <= 1.858440f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[1] <= 19.836340f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[5] <= 174.373917f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[1] <= 21.000139f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[3] <= 480.540131f) {
                                if (x[2] <= 249.876144f) {
                                    if (x[4] <= 165.025131f) {
                                        if (x[3] <= 146.256805f) {
                                            votes[2] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 477.053879f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 471.738083f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                if (x[0] <= 2.986139f) {
                                    if (x[6] <= 65.189053f) {
                                        if (x[4] <= 444.223907f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        }
                        // tree #112
                        if (x[0] <= 4.015783f) {
                            if (x[5] <= 160.255333f) {
                                if (x[3] <= 118.840759f) {
                                    if (x[3] <= 80.065285f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[2] <= 14.140633f) {
                                            if (x[6] <= 84.330284f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 80.229500f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[0] <= 1.849309f) {
                                                    if (x[0] <= 1.729668f) {
                                                        if (x[6] <= 67.625196f) {
                                                            votes[0] += 1;
                                                        } else {
                                                            votes[2] += 1;
                                                        }
                                                    } else {
                                                        if (x[2] <= 22.555466f) {
                                                            votes[0] += 1;
                                                        } else {
                                                            votes[2] += 1;
                                                        }
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 158.990021f) {
                                        if (x[6] <= 68.900381f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 590.000427f) {
                                    if (x[1] <= 79.934383f) {
                                        if (x[5] <= 350.621140f) {
                                            if (x[3] <= 253.749046f) {
                                                if (x[4] <= 419.421242f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 278.626022f) {
                                                    if (x[4] <= 302.067627f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 294.754303f) {
                                                        if (x[2] <= 83.190392f) {
                                                            if (x[0] <= 2.819764f) {
                                                                votes[4] += 1;
                                                            } else {
                                                                votes[1] += 1;
                                                            }
                                                        } else {
                                                            votes[4] += 1;
                                                        }
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #113
                        if (x[4] <= 165.000122f) {
                            if (x[3] <= 150.061783f) {
                                if (x[6] <= 80.023026f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[4] <= 434.925797f) {
                                if (x[5] <= 590.000427f) {
                                    votes[5] += 1;
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #114
                        if (x[3] <= 149.930359f) {
                            if (x[2] <= 16.438725f) {
                                if (x[1] <= 10.070013f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 78.735130f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[4] <= 165.243629f) {
                                votes[1] += 1;
                            } else {
                                if (x[4] <= 434.925797f) {
                                    if (x[1] <= 115.328869f) {
                                        if (x[1] <= 69.712147f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[5] <= 589.409607f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[4] += 1;
                                }
                            }
                        }
                        // tree #115
                        if (x[4] <= 435.073303f) {
                            if (x[0] <= 3.008639f) {
                                if (x[6] <= 80.023026f) {
                                    if (x[5] <= 115.508350f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[5] <= 590.000427f) {
                                            if (x[5] <= 281.624794f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #116
                        if (x[0] <= 4.015175f) {
                            if (x[4] <= 434.925797f) {
                                if (x[5] <= 588.859497f) {
                                    if (x[4] <= 174.641823f) {
                                        if (x[2] <= 14.043220f) {
                                            if (x[2] <= 11.550165f) {
                                                if (x[1] <= 9.986530f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 120.122334f) {
                                                    if (x[6] <= 85.065773f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.797906f) {
                                                if (x[6] <= 78.735130f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 135.395489f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #117
                        if (x[4] <= 434.274185f) {
                            if (x[1] <= 39.593739f) {
                                if (x[0] <= 2.481975f) {
                                    if (x[1] <= 9.998161f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[0] <= 1.804078f) {
                                            if (x[5] <= 256.591072f) {
                                                votes[2] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 286.225113f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 30.127149f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 590.589508f) {
                                    votes[5] += 1;
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[4] += 1;
                        }
                        // tree #118
                        if (x[6] <= 79.967918f) {
                            if (x[2] <= 34.382026f) {
                                votes[0] += 1;
                            } else {
                                if (x[0] <= 4.027761f) {
                                    if (x[5] <= 589.046814f) {
                                        if (x[4] <= 434.274185f) {
                                            if (x[0] <= 3.010404f) {
                                                if (x[3] <= 386.538696f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #119
                        if (x[6] <= 80.023026f) {
                            if (x[4] <= 434.925797f) {
                                if (x[5] <= 590.046631f) {
                                    if (x[3] <= 134.938324f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[5] <= 285.021202f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[4] += 1;
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #120
                        if (x[6] <= 79.956554f) {
                            if (x[5] <= 349.768402f) {
                                if (x[5] <= 115.039330f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[1] <= 30.007546f) {
                                        if (x[6] <= 38.946402f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[4] <= 301.878929f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 590.635712f) {
                                    votes[5] += 1;
                                } else {
                                    votes[3] += 1;
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        int maxIdx = 0;
                        for (int i = 1; i < 6; i++) {
                            if (votes[i] > votes[maxIdx]) maxIdx = i;
                        }
                        return maxIdx;
                    }

                    const char* predictLabel(float *x) {
                        return idxToLabel(predict(x));
                    }

                    const char* idxToLabel(uint8_t classIdx) {
                        switch (classIdx) {
                            case 0: return "clean";
                            case 1: return "construction_dust";
                            case 2: return "humid_haze";
                            case 3: return "industrial_emissions";
                            case 4: return "vehicle_combustion";
                            case 5: return "waste_burning";
                            default: return "unknown";
                        }
                    }
            };
        }
    }
}
