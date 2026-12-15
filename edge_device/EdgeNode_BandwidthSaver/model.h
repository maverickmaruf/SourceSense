#pragma once
#include <cstdint>

// Auto-generated 7-feature RandomForest (30 trees, 6 classes)
// Feature order: [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]
namespace Eloquent {
    namespace ML {
        namespace Port {
            class RandomForest {
                public:
                    int predict(float *x) {
                        uint16_t votes[6] = { 0 };
                        // tree #1
                        if (x[6] <= 84.997288f) {
                            if (x[4] <= 222.935318f) {
                                if (x[5] <= 227.644814f) {
                                    if (x[2] <= 158.551384f) {
                                        if (x[0] <= 1.932182f) {
                                            if (x[0] <= 1.509256f) {
                                                if (x[3] <= 202.574173f) {
                                                    if (x[5] <= 190.932091f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 148.353493f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 96.374062f) {
                                                    if (x[0] <= 1.712361f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.648178f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 161.917084f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 79.858875f) {
                                            if (x[3] <= 236.134216f) {
                                                if (x[4] <= 110.510998f) {
                                                    if (x[1] <= 118.739555f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 114.624500f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 149.827782f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 325.919327f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 481.473557f) {
                                        if (x[1] <= 109.709827f) {
                                            if (x[4] <= 172.092232f) {
                                                if (x[1] <= 71.363319f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[3] <= 181.201675f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.354457f) {
                                                if (x[1] <= 210.969147f) {
                                                    if (x[2] <= 226.430656f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 282.946381f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 341.652664f) {
                                                    if (x[0] <= 1.697288f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 368.218597f) {
                                            if (x[0] <= 1.332439f) {
                                                if (x[6] <= 40.474743f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[3] <= 236.597633f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[2] <= 279.900818f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 361.487152f) {
                                    if (x[5] <= 316.828247f) {
                                        if (x[0] <= 1.664548f) {
                                            if (x[1] <= 261.256622f) {
                                                if (x[6] <= 70.095001f) {
                                                    if (x[4] <= 431.967270f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 267.099930f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 385.979416f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 201.615540f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 260.046402f) {
                                                if (x[1] <= 121.582386f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 552.232147f) {
                                            if (x[4] <= 341.183853f) {
                                                if (x[1] <= 270.748871f) {
                                                    if (x[3] <= 136.245949f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 234.326027f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.253969f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[5] <= 597.694855f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 130.373802f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[0] <= 1.483158f) {
                                            if (x[2] <= 251.897896f) {
                                                if (x[3] <= 419.161911f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #2
                        if (x[5] <= 215.600296f) {
                            if (x[6] <= 84.997288f) {
                                if (x[3] <= 247.931343f) {
                                    if (x[2] <= 107.436565f) {
                                        if (x[0] <= 1.952189f) {
                                            if (x[0] <= 1.236087f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[2] <= 47.833475f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[4] <= 212.738617f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 288.065338f) {
                                            if (x[0] <= 1.764987f) {
                                                if (x[3] <= 196.719330f) {
                                                    if (x[2] <= 249.830482f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.416627f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 96.995712f) {
                                                    if (x[4] <= 73.700211f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.918207f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 273.292923f) {
                                                if (x[5] <= 192.400070f) {
                                                    if (x[0] <= 1.416914f) {
                                                        votes[4] += 1;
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
                                } else {
                                    if (x[1] <= 178.911331f) {
                                        if (x[4] <= 458.951752f) {
                                            if (x[5] <= 81.327385f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[1] <= 142.822205f) {
                                                    if (x[6] <= 49.346485f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.419199f) {
                                            if (x[1] <= 244.488739f) {
                                                if (x[3] <= 322.611969f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[5] <= 129.762024f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 392.317184f) {
                                                    if (x[3] <= 421.116043f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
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
                                votes[1] += 1;
                            }
                        } else {
                            if (x[3] <= 377.586060f) {
                                if (x[4] <= 428.618469f) {
                                    if (x[2] <= 120.647301f) {
                                        if (x[1] <= 53.330019f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[5] <= 387.504059f) {
                                                if (x[2] <= 90.059845f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[6] <= 52.533262f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 466.693008f) {
                                            if (x[0] <= 1.328774f) {
                                                if (x[3] <= 110.428379f) {
                                                    if (x[0] <= 1.279486f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 597.272034f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 331.813644f) {
                                                    if (x[1] <= 203.310585f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 34.266531f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 168.759285f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[5] <= 504.051468f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 213.532188f) {
                                        if (x[1] <= 97.662014f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[3] <= 424.306396f) {
                                    if (x[4] <= 253.523384f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #3
                        if (x[4] <= 228.189857f) {
                            if (x[3] <= 225.015251f) {
                                if (x[5] <= 228.680580f) {
                                    if (x[3] <= 200.101135f) {
                                        if (x[0] <= 1.923872f) {
                                            if (x[5] <= 200.076500f) {
                                                if (x[0] <= 1.522848f) {
                                                    if (x[1] <= 29.500000f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 219.602852f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 79.057175f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 38.302217f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[6] <= 82.018459f) {
                                                if (x[0] <= 1.412205f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[3] <= 213.240761f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 110.051373f) {
                                        votes[4] += 1;
                                    } else {
                                        if (x[5] <= 340.463135f) {
                                            if (x[1] <= 201.359947f) {
                                                if (x[6] <= 46.098518f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 308.180206f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 182.331375f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[5] <= 381.758469f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[6] <= 69.270275f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 382.392181f) {
                                    if (x[0] <= 1.815870f) {
                                        if (x[1] <= 92.984177f) {
                                            if (x[2] <= 107.279068f) {
                                                if (x[4] <= 161.502121f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 403.515961f) {
                                                if (x[5] <= 371.355560f) {
                                                    if (x[3] <= 253.373894f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 358.283173f) {
                                                    if (x[1] <= 229.333626f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    if (x[3] <= 419.745422f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[4] <= 423.283890f) {
                                if (x[6] <= 82.507000f) {
                                    if (x[5] <= 281.436234f) {
                                        if (x[2] <= 373.211258f) {
                                            if (x[3] <= 393.150528f) {
                                                if (x[3] <= 110.953655f) {
                                                    if (x[6] <= 66.274273f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 283.205276f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 295.332870f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[5] <= 207.422646f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 347.341415f) {
                                            if (x[5] <= 597.272034f) {
                                                if (x[4] <= 296.059723f) {
                                                    if (x[5] <= 308.105896f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 181.162498f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 256.856384f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 326.955811f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[4] <= 239.690178f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 415.530533f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[5] <= 317.717072f) {
                                    if (x[3] <= 352.724747f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[3] <= 410.111893f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        }
                        // tree #4
                        if (x[6] <= 84.965343f) {
                            if (x[3] <= 356.470764f) {
                                if (x[3] <= 197.267120f) {
                                    if (x[5] <= 239.807358f) {
                                        if (x[0] <= 1.884244f) {
                                            if (x[0] <= 1.523991f) {
                                                if (x[4] <= 227.403458f) {
                                                    if (x[5] <= 200.540993f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 38.282932f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 121.883369f) {
                                                    if (x[4] <= 199.982147f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 179.919098f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 136.351913f) {
                                                if (x[1] <= 42.771610f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[3] <= 164.734756f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.264757f) {
                                            if (x[5] <= 361.428406f) {
                                                if (x[1] <= 158.151672f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.201946f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 102.698215f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[2] <= 384.218430f) {
                                                    if (x[5] <= 384.343735f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 497.974060f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 117.920582f) {
                                        if (x[4] <= 294.871902f) {
                                            if (x[0] <= 1.776455f) {
                                                if (x[1] <= 93.457829f) {
                                                    if (x[3] <= 208.142433f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 106.539413f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 59.606392f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 99.265438f) {
                                                if (x[4] <= 346.100464f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 86.154881f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[0] <= 1.228276f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 74.272991f) {
                                            if (x[0] <= 1.169023f) {
                                                if (x[6] <= 59.284740f) {
                                                    if (x[5] <= 416.507675f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 318.790192f) {
                                                    if (x[0] <= 1.705712f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 363.820312f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 393.852646f) {
                                    if (x[5] <= 303.287628f) {
                                        if (x[4] <= 249.616203f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[5] <= 139.049095f) {
                                        if (x[2] <= 298.389130f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[2] <= 171.023537f) {
                                            if (x[5] <= 235.405602f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #5
                        if (x[6] <= 84.965343f) {
                            if (x[1] <= 186.605347f) {
                                if (x[2] <= 244.207565f) {
                                    if (x[4] <= 228.419418f) {
                                        if (x[3] <= 199.944443f) {
                                            if (x[0] <= 1.923673f) {
                                                if (x[2] <= 154.598732f) {
                                                    if (x[5] <= 201.613785f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.721958f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 39.293299f) {
                                                    if (x[0] <= 3.088628f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.764481f) {
                                                if (x[1] <= 93.431332f) {
                                                    if (x[5] <= 335.231049f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 196.469170f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 468.668900f) {
                                            if (x[2] <= 96.551865f) {
                                                if (x[1] <= 63.096748f) {
                                                    if (x[4] <= 273.106781f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.954249f) {
                                                    if (x[5] <= 298.777344f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 289.458527f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.796765f) {
                                        if (x[1] <= 180.730049f) {
                                            if (x[2] <= 274.059692f) {
                                                if (x[1] <= 170.600975f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.958882f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[4] <= 209.423546f) {
                                    if (x[1] <= 246.154938f) {
                                        if (x[0] <= 1.891499f) {
                                            if (x[5] <= 256.621643f) {
                                                if (x[4] <= 177.589073f) {
                                                    if (x[0] <= 1.514655f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.312516f) {
                                                    if (x[4] <= 108.275146f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 224.913612f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.238688f) {
                                            if (x[5] <= 171.929184f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[3] <= 255.540916f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[5] <= 412.114563f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 371.792618f) {
                                                if (x[5] <= 187.209579f) {
                                                    if (x[1] <= 327.038147f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 68.441856f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 347.341415f) {
                                        if (x[3] <= 138.338547f) {
                                            if (x[4] <= 326.479706f) {
                                                if (x[6] <= 59.279236f) {
                                                    if (x[5] <= 421.302704f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 431.847824f) {
                                                if (x[5] <= 309.454590f) {
                                                    if (x[1] <= 292.369537f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 597.694855f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 411.429428f) {
                                            if (x[5] <= 338.540100f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #6
                        if (x[0] <= 1.927644f) {
                            if (x[5] <= 215.706619f) {
                                if (x[1] <= 29.207084f) {
                                    if (x[0] <= 1.648730f) {
                                        if (x[6] <= 87.737724f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 91.150253f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[1] <= 87.099308f) {
                                        if (x[6] <= 85.035698f) {
                                            if (x[3] <= 200.083099f) {
                                                if (x[2] <= 65.242947f) {
                                                    if (x[0] <= 1.291246f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 43.524609f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 206.181961f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[0] <= 1.259664f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 84.648262f) {
                                            if (x[4] <= 219.651978f) {
                                                if (x[2] <= 293.304153f) {
                                                    if (x[0] <= 1.712960f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 200.869003f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 413.227798f) {
                                                    if (x[1] <= 268.931290f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 362.158417f) {
                                    if (x[1] <= 104.311512f) {
                                        if (x[2] <= 129.456367f) {
                                            if (x[3] <= 142.348709f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[5] <= 389.470016f) {
                                                    if (x[4] <= 97.731140f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 401.575760f) {
                                            if (x[4] <= 421.850677f) {
                                                if (x[1] <= 165.107971f) {
                                                    if (x[4] <= 230.418953f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 342.861343f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 58.289530f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.124650f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[4] <= 170.048515f) {
                                                    if (x[5] <= 591.149994f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 580.926117f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.442505f) {
                                        if (x[2] <= 172.696808f) {
                                            if (x[3] <= 536.373840f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 406.662155f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[6] <= 78.144188f) {
                                if (x[3] <= 185.503571f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[5] <= 177.080360f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                }
                            } else {
                                votes[0] += 1;
                            }
                        }
                        // tree #7
                        if (x[5] <= 219.274933f) {
                            if (x[6] <= 85.001522f) {
                                if (x[6] <= 80.104919f) {
                                    if (x[0] <= 1.755087f) {
                                        if (x[0] <= 1.404920f) {
                                            if (x[2] <= 246.632584f) {
                                                if (x[6] <= 40.135717f) {
                                                    if (x[3] <= 198.894836f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 160.768364f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.166239f) {
                                                    if (x[3] <= 366.955948f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 292.640213f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 145.150146f) {
                                                if (x[3] <= 238.232544f) {
                                                    if (x[2] <= 101.422367f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 50.186659f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.581759f) {
                                                    if (x[6] <= 61.742384f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 216.117310f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.914983f) {
                                            if (x[2] <= 163.635262f) {
                                                if (x[0] <= 1.809135f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 58.816719f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                } else {
                                    votes[3] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[3] <= 346.629761f) {
                                if (x[0] <= 1.289382f) {
                                    if (x[3] <= 244.172928f) {
                                        if (x[1] <= 118.629440f) {
                                            if (x[1] <= 87.732887f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 554.156250f) {
                                                if (x[3] <= 136.231010f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[1] <= 212.741928f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 62.571657f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 141.901306f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[5] <= 311.148483f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[0] <= 1.204441f) {
                                                    if (x[1] <= 213.119736f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.236550f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 353.761673f) {
                                        if (x[4] <= 310.054581f) {
                                            if (x[0] <= 1.875178f) {
                                                if (x[1] <= 97.071575f) {
                                                    if (x[0] <= 1.445482f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 340.574432f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[2] <= 264.884644f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 597.694855f) {
                                            if (x[0] <= 1.390297f) {
                                                if (x[5] <= 403.038330f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[5] <= 508.319855f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 115.312714f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[4] <= 319.436157f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[1] <= 108.188366f) {
                                    if (x[5] <= 368.073776f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.394407f) {
                                        if (x[2] <= 172.312828f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[5] <= 326.353531f) {
                                                if (x[3] <= 413.169632f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 352.203003f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #8
                        if (x[0] <= 1.925735f) {
                            if (x[6] <= 84.965343f) {
                                if (x[3] <= 351.309006f) {
                                    if (x[5] <= 311.566711f) {
                                        if (x[3] <= 199.524185f) {
                                            if (x[1] <= 90.429623f) {
                                                if (x[4] <= 219.016571f) {
                                                    if (x[1] <= 47.180124f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 263.361954f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 193.462677f) {
                                                    if (x[4] <= 218.966034f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 324.351196f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 300.301361f) {
                                                if (x[1] <= 123.754051f) {
                                                    if (x[4] <= 206.871513f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 268.473526f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.294774f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 161.205032f) {
                                            if (x[1] <= 68.032955f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[5] <= 354.039261f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[5] <= 457.568207f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 597.272034f) {
                                                if (x[3] <= 304.759155f) {
                                                    if (x[4] <= 297.731979f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 324.898926f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 182.568558f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[3] <= 245.257034f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 124.851768f) {
                                        if (x[0] <= 1.243180f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[4] <= 253.556808f) {
                                                if (x[1] <= 108.188366f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 485.804245f) {
                                            if (x[1] <= 211.616135f) {
                                                if (x[3] <= 426.565125f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.398377f) {
                                                    if (x[6] <= 35.220156f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 57.627768f) {
                                                if (x[4] <= 285.466675f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 483.369171f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[3] <= 79.757504f) {
                                if (x[0] <= 2.003311f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                votes[0] += 1;
                            }
                        }
                        // tree #9
                        if (x[0] <= 1.887690f) {
                            if (x[5] <= 222.413506f) {
                                if (x[1] <= 30.500000f) {
                                    if (x[6] <= 85.507832f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[3] <= 197.621162f) {
                                        if (x[5] <= 200.076500f) {
                                            if (x[1] <= 93.260967f) {
                                                if (x[2] <= 116.084267f) {
                                                    if (x[1] <= 55.400919f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 142.266319f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 236.002403f) {
                                                    if (x[6] <= 84.965343f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.477236f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 81.404182f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 406.159821f) {
                                            if (x[6] <= 82.525810f) {
                                                if (x[0] <= 1.172509f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[2] <= 272.075241f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 351.309006f) {
                                    if (x[5] <= 391.391068f) {
                                        if (x[4] <= 423.906067f) {
                                            if (x[2] <= 144.966698f) {
                                                if (x[1] <= 39.286180f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[3] <= 126.932636f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 456.439987f) {
                                                    if (x[3] <= 159.584099f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 52.070875f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 32.198204f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[0] <= 1.207521f) {
                                                if (x[4] <= 225.579918f) {
                                                    if (x[0] <= 1.160601f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 315.703049f) {
                                                    if (x[2] <= 148.632637f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 189.778221f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 574.074646f) {
                                        if (x[4] <= 386.512665f) {
                                            if (x[3] <= 371.344574f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[5] <= 244.900375f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 607.230316f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[1] <= 38.143957f) {
                                if (x[3] <= 147.547150f) {
                                    if (x[4] <= 158.291168f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                if (x[0] <= 1.944603f) {
                                    if (x[1] <= 139.487732f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        }
                        // tree #10
                        if (x[3] <= 354.269012f) {
                            if (x[4] <= 230.417282f) {
                                if (x[0] <= 1.891499f) {
                                    if (x[2] <= 158.530373f) {
                                        if (x[2] <= 46.721621f) {
                                            if (x[4] <= 205.813087f) {
                                                if (x[1] <= 29.500000f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 84.948975f) {
                                                if (x[3] <= 201.227112f) {
                                                    if (x[3] <= 154.190369f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 42.572229f) {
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
                                        if (x[5] <= 227.597313f) {
                                            if (x[0] <= 1.580620f) {
                                                if (x[6] <= 84.670380f) {
                                                    if (x[5] <= 200.355408f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 102.247684f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[0] <= 1.742544f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 304.417511f) {
                                                if (x[0] <= 1.343741f) {
                                                    if (x[6] <= 35.560421f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.701774f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 51.380781f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 42.268763f) {
                                        if (x[4] <= 87.496239f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.942593f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[6] <= 82.507000f) {
                                    if (x[5] <= 387.492004f) {
                                        if (x[4] <= 286.635605f) {
                                            if (x[2] <= 126.860878f) {
                                                if (x[0] <= 1.553650f) {
                                                    if (x[0] <= 1.250233f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.716810f) {
                                                    if (x[2] <= 323.631622f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 431.967270f) {
                                                if (x[2] <= 360.920120f) {
                                                    if (x[1] <= 154.738503f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 195.086693f) {
                                                    if (x[6] <= 58.982365f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 552.232147f) {
                                            if (x[4] <= 348.214218f) {
                                                if (x[1] <= 250.718307f) {
                                                    if (x[0] <= 1.286784f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 729.530884f) {
                                                if (x[4] <= 286.663727f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        } else {
                            if (x[2] <= 305.522324f) {
                                if (x[3] <= 424.306396f) {
                                    if (x[4] <= 386.811234f) {
                                        if (x[0] <= 1.381542f) {
                                            if (x[5] <= 240.953522f) {
                                                votes[4] += 1;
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
                                    votes[5] += 1;
                                }
                            } else {
                                if (x[4] <= 234.623711f) {
                                    if (x[4] <= 207.049721f) {
                                        if (x[5] <= 199.018265f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #11
                        if (x[0] <= 1.887410f) {
                            if (x[5] <= 217.459457f) {
                                if (x[6] <= 84.997288f) {
                                    if (x[3] <= 199.119789f) {
                                        if (x[2] <= 248.787552f) {
                                            if (x[5] <= 199.536903f) {
                                                if (x[0] <= 1.508751f) {
                                                    if (x[1] <= 93.260967f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 130.436729f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 146.660713f) {
                                                if (x[0] <= 1.667540f) {
                                                    if (x[3] <= 177.875595f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 238.613159f) {
                                                    if (x[0] <= 1.510331f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 185.554916f) {
                                            if (x[3] <= 406.335754f) {
                                                if (x[6] <= 33.907005f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[1] <= 97.556564f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 348.979431f) {
                                                if (x[6] <= 67.572319f) {
                                                    if (x[3] <= 252.960411f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.296046f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[1] <= 104.804958f) {
                                    if (x[3] <= 358.316177f) {
                                        if (x[2] <= 92.414131f) {
                                            if (x[6] <= 44.823774f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[0] <= 1.226986f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 173.088203f) {
                                                if (x[5] <= 348.655655f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.214677f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[0] <= 1.339863f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[3] <= 342.562515f) {
                                        if (x[4] <= 417.613281f) {
                                            if (x[0] <= 1.124119f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[4] <= 234.982048f) {
                                                    if (x[3] <= 172.727020f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 466.223022f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.301276f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 371.124451f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[3] <= 380.366486f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[5] <= 238.581451f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[4] <= 256.428261f) {
                                if (x[3] <= 59.418768f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[1] <= 28.038879f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[1] <= 209.942886f) {
                                            if (x[2] <= 174.889061f) {
                                                if (x[6] <= 75.353325f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.944734f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[0] += 1;
                            }
                        }
                        // tree #12
                        if (x[4] <= 228.189857f) {
                            if (x[0] <= 1.927644f) {
                                if (x[6] <= 84.997288f) {
                                    if (x[5] <= 199.721710f) {
                                        if (x[3] <= 200.104149f) {
                                            if (x[0] <= 1.605416f) {
                                                if (x[1] <= 216.110756f) {
                                                    if (x[0] <= 1.183015f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 48.516485f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 145.282440f) {
                                                    if (x[5] <= 81.678123f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 308.274338f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 78.250896f) {
                                                if (x[6] <= 54.960350f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.417474f) {
                                                    if (x[2] <= 239.421188f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 238.172592f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.379780f) {
                                            if (x[1] <= 102.974392f) {
                                                if (x[3] <= 254.178398f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.178016f) {
                                                    if (x[5] <= 379.190567f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 621.929443f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 132.979164f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[2] <= 205.699844f) {
                                                    if (x[0] <= 1.497026f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 305.295135f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[0] <= 1.951413f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        } else {
                            if (x[3] <= 388.767441f) {
                                if (x[5] <= 365.379013f) {
                                    if (x[4] <= 269.181305f) {
                                        if (x[0] <= 1.663326f) {
                                            if (x[0] <= 1.356090f) {
                                                if (x[2] <= 120.594425f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[2] <= 293.163361f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 44.213081f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[1] <= 118.929146f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 177.178459f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[2] <= 299.028992f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 289.514328f) {
                                            if (x[0] <= 1.167809f) {
                                                if (x[6] <= 52.765533f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 192.244995f) {
                                                    if (x[6] <= 52.147398f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 38.282932f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.292425f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 253.113205f) {
                                        if (x[0] <= 1.258093f) {
                                            if (x[5] <= 463.935760f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 279.720688f) {
                                                if (x[4] <= 355.315353f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 366.026245f) {
                                            if (x[2] <= 360.548996f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[1] <= 332.726318f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[4] <= 451.766418f) {
                                    if (x[1] <= 101.209660f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #13
                        if (x[6] <= 84.908730f) {
                            if (x[0] <= 1.768156f) {
                                if (x[2] <= 156.444633f) {
                                    if (x[3] <= 198.433464f) {
                                        if (x[5] <= 201.613785f) {
                                            if (x[4] <= 219.083748f) {
                                                if (x[4] <= 210.139275f) {
                                                    if (x[2] <= 142.430756f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 266.669495f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[6] <= 54.083160f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 96.983746f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[0] <= 1.323217f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 373.211029f) {
                                            if (x[2] <= 108.096851f) {
                                                if (x[1] <= 56.906765f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[6] <= 58.728205f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 348.655655f) {
                                                    if (x[0] <= 1.311554f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 155.107002f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[6] <= 47.104919f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 346.147293f) {
                                        if (x[5] <= 353.604523f) {
                                            if (x[3] <= 197.432594f) {
                                                if (x[4] <= 224.172729f) {
                                                    if (x[1] <= 271.647064f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 409.119202f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 377.588364f) {
                                                    if (x[5] <= 172.502998f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 430.899689f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.124119f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[3] <= 257.939957f) {
                                                    if (x[2] <= 289.517120f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 268.940933f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 162.297325f) {
                                            if (x[1] <= 147.527107f) {
                                                if (x[6] <= 51.957764f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 40.519133f) {
                                                if (x[5] <= 468.289459f) {
                                                    if (x[2] <= 295.718399f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 419.512283f) {
                                                    if (x[6] <= 62.590197f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[6] <= 78.046314f) {
                                    if (x[0] <= 1.951413f) {
                                        if (x[5] <= 200.449127f) {
                                            if (x[2] <= 203.336166f) {
                                                if (x[1] <= 60.322033f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 107.239082f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #14
                        if (x[0] <= 1.925735f) {
                            if (x[6] <= 84.965343f) {
                                if (x[3] <= 371.124451f) {
                                    if (x[4] <= 219.805901f) {
                                        if (x[1] <= 113.253727f) {
                                            if (x[4] <= 87.946617f) {
                                                if (x[3] <= 67.875759f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[3] <= 174.696983f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 55.081726f) {
                                                    if (x[3] <= 193.413254f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 108.493374f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.743428f) {
                                                if (x[5] <= 200.519936f) {
                                                    if (x[5] <= 43.636347f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 305.410095f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 165.612968f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 311.566711f) {
                                            if (x[2] <= 166.170036f) {
                                                if (x[2] <= 83.318493f) {
                                                    if (x[2] <= 68.190186f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 108.812866f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 300.301361f) {
                                                    if (x[5] <= 277.996323f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 231.939697f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 32.412056f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[0] <= 1.265607f) {
                                                    if (x[3] <= 242.851562f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 355.918808f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.449806f) {
                                        if (x[4] <= 89.278976f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[5] <= 91.065201f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[4] <= 395.915405f) {
                                                    if (x[2] <= 155.032082f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 214.866913f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 427.991867f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[4] <= 80.752476f) {
                                if (x[0] <= 2.164078f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                if (x[2] <= 116.570347f) {
                                    if (x[3] <= 115.845821f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        }
                        // tree #15
                        if (x[5] <= 228.269562f) {
                            if (x[3] <= 227.604675f) {
                                if (x[6] <= 84.969578f) {
                                    if (x[2] <= 146.658760f) {
                                        if (x[5] <= 199.825348f) {
                                            if (x[3] <= 200.083099f) {
                                                if (x[0] <= 1.927721f) {
                                                    if (x[1] <= 89.458557f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 172.047287f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 66.868450f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 80.104919f) {
                                            if (x[5] <= 188.098625f) {
                                                if (x[0] <= 1.721958f) {
                                                    if (x[4] <= 225.599480f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.918207f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.751435f) {
                                                    if (x[4] <= 224.762260f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[0] <= 1.172441f) {
                                    if (x[4] <= 299.008179f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[4] <= 377.916428f) {
                                        if (x[1] <= 161.523087f) {
                                            if (x[3] <= 391.716003f) {
                                                if (x[4] <= 232.453667f) {
                                                    if (x[2] <= 177.837944f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 264.217941f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 323.127228f) {
                                                if (x[1] <= 265.859436f) {
                                                    if (x[3] <= 277.870148f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 352.183548f) {
                                                    if (x[1] <= 191.267593f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 491.524948f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 106.829750f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[2] <= 211.289421f) {
                                                if (x[2] <= 139.559769f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 345.408569f) {
                                if (x[4] <= 423.557281f) {
                                    if (x[1] <= 103.827599f) {
                                        if (x[0] <= 1.631552f) {
                                            if (x[1] <= 54.297779f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[3] <= 277.897385f) {
                                                    if (x[5] <= 395.421738f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.349561f) {
                                            if (x[3] <= 184.473984f) {
                                                if (x[0] <= 1.318652f) {
                                                    if (x[6] <= 41.371765f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 738.693756f) {
                                                    if (x[0] <= 1.161017f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 333.750916f) {
                                                if (x[1] <= 214.114700f) {
                                                    if (x[6] <= 66.942280f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 286.658691f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.386225f) {
                                                    if (x[4] <= 185.061722f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 330.391495f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 166.535187f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            } else {
                                if (x[1] <= 95.137253f) {
                                    votes[5] += 1;
                                } else {
                                    if (x[3] <= 370.824509f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[3] <= 393.852646f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[5] <= 264.658264f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        // tree #16
                        if (x[1] <= 162.134804f) {
                            if (x[0] <= 1.923872f) {
                                if (x[1] <= 30.008608f) {
                                    if (x[6] <= 85.471062f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[1] <= 81.091179f) {
                                        if (x[6] <= 85.012802f) {
                                            if (x[6] <= 79.030727f) {
                                                if (x[4] <= 219.460892f) {
                                                    if (x[3] <= 200.164017f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 62.136574f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 165.780815f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 200.265892f) {
                                            if (x[3] <= 206.969421f) {
                                                if (x[6] <= 84.648262f) {
                                                    if (x[4] <= 218.669113f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.497599f) {
                                                    if (x[3] <= 391.568695f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 438.460907f) {
                                                if (x[1] <= 104.904713f) {
                                                    if (x[5] <= 364.123993f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 383.527832f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 273.559692f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[6] <= 77.950142f) {
                                    if (x[4] <= 80.752476f) {
                                        if (x[5] <= 164.664116f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        } else {
                            if (x[3] <= 346.147293f) {
                                if (x[3] <= 197.308945f) {
                                    if (x[5] <= 227.685448f) {
                                        if (x[6] <= 84.468311f) {
                                            if (x[4] <= 234.696075f) {
                                                if (x[0] <= 1.667540f) {
                                                    if (x[2] <= 250.794029f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 182.283447f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 228.763062f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[6] <= 49.737179f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.209760f) {
                                            if (x[2] <= 258.984482f) {
                                                votes[2] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[2] <= 253.512924f) {
                                                if (x[1] <= 180.485703f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 395.868439f) {
                                                    if (x[4] <= 271.375427f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 604.620789f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 308.408417f) {
                                        if (x[1] <= 295.238251f) {
                                            if (x[2] <= 374.922028f) {
                                                if (x[2] <= 228.656746f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[2] <= 333.466461f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[2] <= 415.787674f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.256982f) {
                                            if (x[4] <= 158.655807f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[1] <= 234.547951f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 443.883255f) {
                                                if (x[1] <= 214.038956f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[4] <= 248.138695f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 511.814026f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 393.852646f) {
                                    if (x[0] <= 1.287878f) {
                                        if (x[6] <= 54.525740f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #17
                        if (x[3] <= 345.751831f) {
                            if (x[6] <= 84.997288f) {
                                if (x[0] <= 1.927825f) {
                                    if (x[4] <= 219.820671f) {
                                        if (x[2] <= 158.530373f) {
                                            if (x[5] <= 199.536903f) {
                                                if (x[3] <= 202.509186f) {
                                                    if (x[0] <= 1.628998f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 75.030266f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 396.154816f) {
                                                    if (x[6] <= 61.049047f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 198.892723f) {
                                                if (x[0] <= 1.724861f) {
                                                    if (x[5] <= 218.141022f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 115.243088f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.204080f) {
                                                    if (x[1] <= 230.717911f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 250.942505f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 387.466583f) {
                                            if (x[4] <= 269.537750f) {
                                                if (x[0] <= 1.658531f) {
                                                    if (x[5] <= 255.799637f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 269.051208f) {
                                                    if (x[5] <= 338.517899f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.290681f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 216.985687f) {
                                                if (x[0] <= 1.308171f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 366.189606f) {
                                                    if (x[1] <= 267.527893f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 38.143957f) {
                                        if (x[6] <= 53.448280f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[3] <= 390.501129f) {
                                if (x[1] <= 150.851158f) {
                                    if (x[1] <= 94.353630f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[4] += 1;
                                    }
                                } else {
                                    if (x[1] <= 232.778786f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[4] <= 213.078812f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.442505f) {
                                    if (x[3] <= 424.306396f) {
                                        if (x[3] <= 410.164688f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #18
                        if (x[5] <= 239.209518f) {
                            if (x[4] <= 233.385269f) {
                                if (x[3] <= 242.610527f) {
                                    if (x[6] <= 85.001522f) {
                                        if (x[0] <= 1.914983f) {
                                            if (x[0] <= 1.587578f) {
                                                if (x[3] <= 199.790710f) {
                                                    if (x[5] <= 200.538979f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 64.629944f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 214.404839f) {
                                                    if (x[3] <= 194.934189f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 149.898003f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 55.117764f) {
                                                if (x[6] <= 75.353325f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[3] <= 382.778366f) {
                                        if (x[3] <= 255.782455f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[2] <= 152.845268f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[2] <= 310.230652f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 205.864677f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[1] <= 274.978851f) {
                                    if (x[2] <= 274.363190f) {
                                        if (x[6] <= 79.021076f) {
                                            if (x[6] <= 54.723297f) {
                                                if (x[0] <= 1.716810f) {
                                                    if (x[5] <= 91.367687f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 79.187256f) {
                                                    if (x[3] <= 192.592850f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 106.027161f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 205.151825f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[4] <= 398.880615f) {
                                                if (x[2] <= 340.608856f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 250.906120f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[5] <= 640.399536f) {
                                if (x[1] <= 104.311512f) {
                                    if (x[5] <= 396.154816f) {
                                        if (x[3] <= 188.599655f) {
                                            if (x[6] <= 62.202749f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 291.020630f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[4] <= 329.078064f) {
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
                                    if (x[5] <= 311.566483f) {
                                        if (x[0] <= 1.357634f) {
                                            if (x[4] <= 182.367477f) {
                                                if (x[0] <= 1.230405f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 355.433777f) {
                                                    if (x[3] <= 173.208282f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.443627f) {
                                                if (x[3] <= 185.827026f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 290.414474f) {
                                                    if (x[4] <= 251.365486f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 336.331375f) {
                                            if (x[4] <= 322.528854f) {
                                                if (x[1] <= 244.764709f) {
                                                    if (x[2] <= 276.884109f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 277.506866f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 178.418495f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[6] <= 57.889912f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 56.411263f) {
                                                if (x[5] <= 453.246475f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[0] <= 1.297722f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 356.745743f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[2] <= 256.247818f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[5] <= 709.694702f) {
                                    if (x[6] <= 45.536366f) {
                                        votes[2] += 1;
                                    } else {
                                        if (x[6] <= 59.403574f) {
                                            votes[2] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 289.686462f) {
                                        votes[2] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            }
                        }
                        // tree #19
                        if (x[3] <= 342.701614f) {
                            if (x[6] <= 84.997288f) {
                                if (x[5] <= 299.158600f) {
                                    if (x[3] <= 200.083099f) {
                                        if (x[0] <= 1.887410f) {
                                            if (x[5] <= 200.538979f) {
                                                if (x[4] <= 219.255112f) {
                                                    if (x[4] <= 64.456581f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 40.367737f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 207.410126f) {
                                                    if (x[4] <= 233.029060f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 238.213501f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 84.548271f) {
                                                if (x[4] <= 79.408463f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 65.642040f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[0] <= 2.069171f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 228.491867f) {
                                            if (x[0] <= 1.810272f) {
                                                if (x[4] <= 188.556557f) {
                                                    if (x[1] <= 80.737988f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 97.598801f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.682130f) {
                                                if (x[6] <= 56.850586f) {
                                                    if (x[0] <= 1.207298f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 128.398407f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 105.047123f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 105.709961f) {
                                        if (x[5] <= 385.268387f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 104.411266f) {
                                            if (x[5] <= 396.154816f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.206821f) {
                                                if (x[3] <= 136.516449f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[2] <= 273.930099f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 32.198204f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[0] <= 1.328571f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[0] <= 1.522867f) {
                                if (x[0] <= 1.380252f) {
                                    if (x[5] <= 85.327259f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[5] <= 576.169647f) {
                                            if (x[4] <= 432.511963f) {
                                                if (x[3] <= 391.351410f) {
                                                    if (x[5] <= 210.012917f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 625.157776f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 416.604675f) {
                                        votes[4] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                votes[4] += 1;
                            }
                        }
                        // tree #20
                        if (x[5] <= 228.269562f) {
                            if (x[0] <= 1.885185f) {
                                if (x[6] <= 85.001522f) {
                                    if (x[0] <= 1.452259f) {
                                        if (x[1] <= 236.619408f) {
                                            if (x[0] <= 1.153180f) {
                                                if (x[4] <= 130.329010f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[1] <= 112.903706f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 200.083099f) {
                                                    if (x[1] <= 92.473637f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 347.196487f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 34.406023f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[2] <= 306.643494f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[0] <= 1.290681f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 219.220551f) {
                                            if (x[5] <= 128.657585f) {
                                                if (x[0] <= 1.544124f) {
                                                    if (x[3] <= 187.821991f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 123.811653f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 94.552319f) {
                                                    if (x[5] <= 154.659897f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 195.729309f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.672496f) {
                                                if (x[5] <= 117.999249f) {
                                                    if (x[3] <= 259.675797f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.503788f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[2] <= 86.396622f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[2] <= 121.154778f) {
                                        if (x[0] <= 2.101108f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 91.868523f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[2] <= 220.137253f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[5] <= 393.785400f) {
                                if (x[3] <= 346.629761f) {
                                    if (x[1] <= 103.827599f) {
                                        if (x[0] <= 1.451654f) {
                                            if (x[5] <= 251.175003f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[0] <= 1.261517f) {
                                                    if (x[6] <= 56.193789f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 270.679932f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 325.675385f) {
                                            if (x[2] <= 352.449326f) {
                                                if (x[4] <= 324.552856f) {
                                                    if (x[5] <= 320.491791f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.259936f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 129.550827f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    if (x[2] <= 177.122704f) {
                                        if (x[5] <= 288.053162f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.431161f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 361.907288f) {
                                    if (x[0] <= 1.126852f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[1] <= 243.865273f) {
                                            if (x[3] <= 235.150871f) {
                                                if (x[0] <= 1.331318f) {
                                                    if (x[2] <= 230.508789f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 231.987198f) {
                                                    if (x[4] <= 172.548103f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.323649f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 601.061035f) {
                                                if (x[0] <= 1.331836f) {
                                                    if (x[4] <= 223.494553f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 57.929518f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 506.793869f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[0] <= 1.365830f) {
                                            if (x[2] <= 231.361481f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #21
                        if (x[3] <= 345.751831f) {
                            if (x[6] <= 84.965343f) {
                                if (x[5] <= 307.787201f) {
                                    if (x[3] <= 197.432594f) {
                                        if (x[4] <= 229.712814f) {
                                            if (x[1] <= 29.745637f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[2] <= 177.444183f) {
                                                    if (x[0] <= 1.920224f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 50.749760f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 32.208740f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[0] <= 1.656198f) {
                                                    if (x[6] <= 50.826365f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 253.105095f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.714866f) {
                                            if (x[2] <= 252.011566f) {
                                                if (x[4] <= 257.655289f) {
                                                    if (x[1] <= 94.324959f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 139.966370f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.360026f) {
                                                    if (x[0] <= 1.156983f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 355.061783f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 204.671028f) {
                                                if (x[5] <= 133.776749f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 66.107769f) {
                                        votes[4] += 1;
                                    } else {
                                        if (x[0] <= 1.204441f) {
                                            if (x[3] <= 147.398392f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[4] <= 113.858528f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[5] <= 519.872437f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 390.894806f) {
                                                if (x[2] <= 221.789543f) {
                                                    if (x[3] <= 240.626266f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 267.485153f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 311.053574f) {
                                                    if (x[0] <= 1.389362f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[0] <= 1.527193f) {
                                if (x[6] <= 44.467039f) {
                                    if (x[5] <= 119.265759f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[3] <= 388.767441f) {
                                        if (x[6] <= 69.158638f) {
                                            if (x[1] <= 212.597679f) {
                                                if (x[5] <= 217.432434f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 254.206360f) {
                                            if (x[6] <= 51.752268f) {
                                                votes[5] += 1;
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
                        // tree #22
                        if (x[0] <= 1.923872f) {
                            if (x[5] <= 219.274933f) {
                                if (x[3] <= 207.110977f) {
                                    if (x[6] <= 84.997288f) {
                                        if (x[4] <= 220.092537f) {
                                            if (x[0] <= 1.571328f) {
                                                if (x[5] <= 199.721710f) {
                                                    if (x[2] <= 255.676285f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 55.168631f) {
                                                    if (x[0] <= 1.726573f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 189.043289f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 324.271683f) {
                                                if (x[0] <= 1.575499f) {
                                                    if (x[5] <= 107.308342f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 326.210556f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[1] <= 185.554916f) {
                                        if (x[6] <= 79.799141f) {
                                            if (x[0] <= 1.480362f) {
                                                if (x[3] <= 410.142670f) {
                                                    if (x[4] <= 353.523270f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 108.924984f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 96.550999f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[0] <= 1.247214f) {
                                                if (x[1] <= 291.398438f) {
                                                    if (x[1] <= 227.655350f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 236.290199f) {
                                                    if (x[6] <= 62.408598f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 285.901398f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[2] <= 140.112679f) {
                                    if (x[1] <= 52.130970f) {
                                        if (x[3] <= 211.169250f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 372.219116f) {
                                            if (x[4] <= 482.997818f) {
                                                if (x[3] <= 270.318329f) {
                                                    if (x[3] <= 191.321609f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.319953f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.372995f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 229.531120f) {
                                        if (x[3] <= 320.065155f) {
                                            if (x[5] <= 312.080566f) {
                                                if (x[0] <= 1.223851f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[5] <= 256.860336f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 391.999817f) {
                                                    if (x[6] <= 54.443897f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 71.786175f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 107.347046f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[4] <= 349.342682f) {
                                                    if (x[5] <= 506.793869f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 475.208450f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.339726f) {
                                            if (x[5] <= 656.786621f) {
                                                if (x[0] <= 1.180362f) {
                                                    if (x[1] <= 349.155655f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 270.733398f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 619.188507f) {
                                                if (x[3] <= 352.847137f) {
                                                    if (x[6] <= 57.857363f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[6] <= 78.048016f) {
                                if (x[2] <= 83.201836f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                votes[0] += 1;
                            }
                        }
                        // tree #23
                        if (x[6] <= 84.965343f) {
                            if (x[4] <= 230.340454f) {
                                if (x[2] <= 155.159958f) {
                                    if (x[3] <= 200.164017f) {
                                        if (x[0] <= 1.952189f) {
                                            if (x[2] <= 117.251526f) {
                                                if (x[5] <= 194.658653f) {
                                                    if (x[3] <= 156.025131f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 87.988789f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[0] <= 1.451668f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 371.591064f) {
                                            if (x[3] <= 311.395187f) {
                                                if (x[2] <= 119.138817f) {
                                                    if (x[5] <= 161.163147f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 98.912479f) {
                                                        votes[2] += 1;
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
                                    }
                                } else {
                                    if (x[3] <= 276.244263f) {
                                        if (x[1] <= 109.856655f) {
                                            if (x[6] <= 73.916172f) {
                                                if (x[0] <= 1.921837f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.724861f) {
                                                if (x[5] <= 219.128540f) {
                                                    if (x[4] <= 218.615173f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.205730f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 199.872292f) {
                                                    if (x[5] <= 214.033920f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 165.551857f) {
                                            if (x[2] <= 189.374863f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 394.915619f) {
                                                if (x[0] <= 1.211992f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[2] <= 295.249374f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 191.971321f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[2] <= 120.632446f) {
                                    if (x[5] <= 321.606277f) {
                                        if (x[0] <= 1.549613f) {
                                            if (x[0] <= 1.279553f) {
                                                if (x[3] <= 297.857391f) {
                                                    if (x[6] <= 49.851877f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 79.860611f) {
                                                    if (x[4] <= 310.419052f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[6] <= 74.912659f) {
                                        if (x[3] <= 353.979828f) {
                                            if (x[5] <= 328.269608f) {
                                                if (x[2] <= 445.238693f) {
                                                    if (x[0] <= 1.863931f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 54.004488f) {
                                                    if (x[2] <= 196.738472f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.256657f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 326.552750f) {
                                                if (x[4] <= 380.966827f) {
                                                    if (x[6] <= 62.395807f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 150.826279f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[4] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #24
                        if (x[6] <= 84.933460f) {
                            if (x[0] <= 1.815773f) {
                                if (x[4] <= 219.820671f) {
                                    if (x[2] <= 205.092476f) {
                                        if (x[5] <= 199.536903f) {
                                            if (x[3] <= 201.454765f) {
                                                if (x[2] <= 94.521347f) {
                                                    if (x[5] <= 96.374062f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 53.548084f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 348.971527f) {
                                                    if (x[2] <= 134.412346f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 383.527832f) {
                                                if (x[0] <= 1.443002f) {
                                                    if (x[2] <= 134.320084f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 377.973633f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.273668f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 303.948624f) {
                                            if (x[1] <= 158.701286f) {
                                                if (x[3] <= 104.510601f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[5] <= 219.128540f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 196.867645f) {
                                                    if (x[2] <= 310.782333f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 321.419052f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 108.242878f) {
                                                if (x[3] <= 360.272217f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 400.571777f) {
                                                    if (x[3] <= 350.547333f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 391.254135f) {
                                        if (x[5] <= 315.529495f) {
                                            if (x[1] <= 261.256622f) {
                                                if (x[4] <= 292.473679f) {
                                                    if (x[2] <= 133.565407f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 43.961466f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 320.983047f) {
                                                    if (x[4] <= 305.542542f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.258279f) {
                                                if (x[4] <= 345.233521f) {
                                                    if (x[2] <= 237.014503f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 387.466583f) {
                                                    if (x[2] <= 268.076645f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 258.915604f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 263.010681f) {
                                            if (x[0] <= 1.335033f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.925735f) {
                                    if (x[2] <= 203.336166f) {
                                        if (x[1] <= 57.500000f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    if (x[1] <= 38.213509f) {
                                        if (x[3] <= 168.933250f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #25
                        if (x[4] <= 227.015007f) {
                            if (x[2] <= 130.299217f) {
                                if (x[6] <= 85.001522f) {
                                    if (x[5] <= 201.466858f) {
                                        if (x[2] <= 70.005653f) {
                                            if (x[0] <= 1.772600f) {
                                                if (x[4] <= 166.352806f) {
                                                    if (x[2] <= 61.608326f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 42.500000f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 2.007742f) {
                                                if (x[4] <= 68.586468f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[3] <= 198.433464f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 292.674850f) {
                                            if (x[2] <= 97.770664f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[1] <= 88.883469f) {
                                    if (x[3] <= 152.446487f) {
                                        if (x[1] <= 77.874863f) {
                                            if (x[6] <= 43.577892f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.912436f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 93.122101f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[0] <= 2.625226f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 186.591362f) {
                                        if (x[1] <= 109.856655f) {
                                            if (x[6] <= 84.525406f) {
                                                if (x[2] <= 167.078087f) {
                                                    if (x[2] <= 138.258911f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 131.705215f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[2] <= 274.853424f) {
                                                if (x[6] <= 84.764824f) {
                                                    if (x[5] <= 205.162575f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 197.972412f) {
                                                    if (x[4] <= 175.960060f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 318.280121f) {
                                            if (x[5] <= 227.973076f) {
                                                if (x[6] <= 84.474880f) {
                                                    if (x[4] <= 54.822834f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 404.394226f) {
                                                    if (x[0] <= 1.350220f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 360.861176f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.298615f) {
                                                if (x[3] <= 377.218994f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 41.880507f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 406.662155f) {
                                if (x[2] <= 172.504471f) {
                                    if (x[0] <= 1.803047f) {
                                        if (x[4] <= 253.115723f) {
                                            if (x[2] <= 91.806282f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 299.290665f) {
                                                if (x[5] <= 363.169296f) {
                                                    if (x[3] <= 245.625580f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 119.745811f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    if (x[4] <= 431.928864f) {
                                        if (x[3] <= 311.071671f) {
                                            if (x[0] <= 1.870447f) {
                                                if (x[2] <= 206.570869f) {
                                                    if (x[2] <= 199.239464f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 278.323273f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.252401f) {
                                                if (x[6] <= 52.260851f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 315.072083f) {
                                            if (x[5] <= 251.667435f) {
                                                votes[4] += 1;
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
                        }
                        // tree #26
                        if (x[6] <= 84.937695f) {
                            if (x[3] <= 353.430573f) {
                                if (x[3] <= 200.083099f) {
                                    if (x[4] <= 224.121780f) {
                                        if (x[1] <= 158.183685f) {
                                            if (x[6] <= 79.945759f) {
                                                if (x[2] <= 180.351280f) {
                                                    if (x[5] <= 219.517052f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 263.908867f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[2] <= 286.449219f) {
                                                if (x[5] <= 189.399147f) {
                                                    if (x[5] <= 166.900345f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 262.082062f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 186.852219f) {
                                                    if (x[6] <= 55.626528f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 200.357422f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 392.938202f) {
                                            if (x[5] <= 239.235023f) {
                                                if (x[5] <= 209.215759f) {
                                                    if (x[3] <= 157.484383f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.326879f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 124.079445f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[6] <= 48.655558f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 231.761360f) {
                                                if (x[1] <= 85.630356f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 308.366745f) {
                                        if (x[3] <= 227.937286f) {
                                            if (x[0] <= 1.830240f) {
                                                if (x[3] <= 216.691856f) {
                                                    if (x[2] <= 218.701622f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 220.971001f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 2.100557f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 168.626808f) {
                                                if (x[0] <= 1.500811f) {
                                                    if (x[6] <= 57.593054f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 300.301361f) {
                                                    if (x[4] <= 157.230583f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 374.805099f) {
                                            if (x[2] <= 152.496231f) {
                                                if (x[1] <= 81.247330f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 621.228699f) {
                                                    if (x[4] <= 281.269089f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.261585f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 406.159821f) {
                                    if (x[4] <= 311.400284f) {
                                        if (x[0] <= 1.385449f) {
                                            if (x[0] <= 1.198131f) {
                                                votes[5] += 1;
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
                                    if (x[4] <= 395.866898f) {
                                        if (x[3] <= 424.306396f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 52.796867f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #27
                        if (x[6] <= 84.937695f) {
                            if (x[0] <= 1.840089f) {
                                if (x[2] <= 154.142876f) {
                                    if (x[5] <= 199.825348f) {
                                        if (x[4] <= 219.831764f) {
                                            if (x[2] <= 141.032051f) {
                                                if (x[5] <= 116.632622f) {
                                                    if (x[5] <= 50.594879f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.419345f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 135.885445f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 463.888245f) {
                                                if (x[5] <= 68.993698f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[4] <= 401.770294f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 453.031189f) {
                                            if (x[2] <= 120.769299f) {
                                                if (x[3] <= 395.395111f) {
                                                    if (x[0] <= 1.515590f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 171.551765f) {
                                                    if (x[5] <= 390.344757f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 254.326744f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 346.726440f) {
                                        if (x[6] <= 74.962765f) {
                                            if (x[3] <= 198.476479f) {
                                                if (x[1] <= 181.062599f) {
                                                    if (x[6] <= 32.236671f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 60.304762f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 422.051559f) {
                                                    if (x[5] <= 307.868362f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.290066f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.436789f) {
                                                if (x[6] <= 77.206318f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 146.742584f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 426.005829f) {
                                            if (x[3] <= 393.852646f) {
                                                if (x[0] <= 1.295543f) {
                                                    if (x[3] <= 372.109741f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 425.755310f) {
                                                    if (x[2] <= 310.690720f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.910450f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[0] <= 1.954220f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #28
                        if (x[6] <= 84.965343f) {
                            if (x[0] <= 1.920224f) {
                                if (x[5] <= 200.754723f) {
                                    if (x[4] <= 219.306602f) {
                                        if (x[2] <= 249.830482f) {
                                            if (x[1] <= 60.048468f) {
                                                if (x[6] <= 38.747963f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[0] <= 1.605416f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 50.080278f) {
                                                    if (x[4] <= 132.976433f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 200.626572f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 197.552757f) {
                                                if (x[0] <= 1.681445f) {
                                                    if (x[0] <= 1.359644f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 124.288254f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 231.380188f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[4] <= 147.524162f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 290.293289f) {
                                            if (x[3] <= 412.936249f) {
                                                if (x[5] <= 87.017235f) {
                                                    if (x[2] <= 84.918316f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 284.338684f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 302.140137f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 390.988007f) {
                                        if (x[3] <= 348.239914f) {
                                            if (x[1] <= 137.984573f) {
                                                if (x[2] <= 116.639217f) {
                                                    if (x[6] <= 61.326626f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 166.098602f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 331.729294f) {
                                                    if (x[4] <= 377.121948f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 50.880489f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.431161f) {
                                                if (x[0] <= 1.244914f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[1] <= 186.247002f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.387479f) {
                                            if (x[4] <= 354.846207f) {
                                                if (x[1] <= 237.569794f) {
                                                    if (x[5] <= 481.132782f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 182.732803f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 203.960800f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 342.650650f) {
                                                if (x[5] <= 447.309998f) {
                                                    if (x[1] <= 187.467064f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 549.100616f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.941087f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        } else {
                            votes[1] += 1;
                        }
                        // tree #29
                        if (x[3] <= 360.490768f) {
                            if (x[0] <= 1.887690f) {
                                if (x[3] <= 207.676659f) {
                                    if (x[0] <= 1.524074f) {
                                        if (x[6] <= 84.980858f) {
                                            if (x[5] <= 201.121033f) {
                                                if (x[3] <= 197.337036f) {
                                                    if (x[4] <= 219.083748f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 232.999924f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 131.302124f) {
                                                    if (x[1] <= 74.271431f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.397768f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[2] <= 56.618156f) {
                                            if (x[6] <= 86.957680f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.763284f) {
                                                if (x[2] <= 258.635559f) {
                                                    if (x[2] <= 198.898361f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 79.484932f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 152.339417f) {
                                                    if (x[6] <= 72.710583f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 133.305206f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 134.495384f) {
                                        if (x[4] <= 269.181305f) {
                                            if (x[2] <= 149.782822f) {
                                                if (x[6] <= 76.224258f) {
                                                    if (x[2] <= 92.414131f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 233.034920f) {
                                                if (x[3] <= 223.234207f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 297.446228f) {
                                                    if (x[1] <= 106.173935f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.223450f) {
                                            if (x[5] <= 224.225227f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[2] <= 273.144272f) {
                                                    if (x[1] <= 162.633041f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 278.239090f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 307.212158f) {
                                                if (x[4] <= 382.973053f) {
                                                    if (x[2] <= 445.195282f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 546.368500f) {
                                                    if (x[5] <= 394.617325f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 604.064453f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.951413f) {
                                    if (x[0] <= 1.904575f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        } else {
                            if (x[0] <= 1.439370f) {
                                if (x[6] <= 37.601305f) {
                                    if (x[3] <= 446.234161f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[1] <= 137.805168f) {
                                        if (x[0] <= 1.271641f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[4] <= 202.650154f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 488.376999f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[1] <= 305.614594f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[4] <= 281.322815f) {
                                    votes[5] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #30
                        if (x[6] <= 84.997288f) {
                            if (x[5] <= 263.854935f) {
                                if (x[4] <= 234.655533f) {
                                    if (x[3] <= 199.221542f) {
                                        if (x[6] <= 80.104919f) {
                                            if (x[1] <= 29.767338f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[0] <= 1.887410f) {
                                                    if (x[2] <= 266.147964f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 42.183189f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 380.478180f) {
                                            if (x[1] <= 73.328987f) {
                                                if (x[4] <= 146.156097f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.682130f) {
                                                    if (x[5] <= 79.257732f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 57.278955f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 193.301949f) {
                                                if (x[1] <= 182.475143f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 265.373718f) {
                                        if (x[2] <= 180.931305f) {
                                            if (x[0] <= 1.789053f) {
                                                if (x[4] <= 284.128021f) {
                                                    if (x[0] <= 1.261229f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 356.077698f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 123.664764f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[2] <= 345.821960f) {
                                                    if (x[0] <= 1.195671f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 354.239914f) {
                                            if (x[4] <= 281.677414f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 335.536850f) {
                                    if (x[5] <= 391.391068f) {
                                        if (x[2] <= 145.821426f) {
                                            if (x[3] <= 191.321609f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[2] <= 116.728397f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 307.717590f) {
                                                if (x[2] <= 227.387535f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[5] <= 286.351959f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 165.742683f) {
                                                    if (x[6] <= 52.492989f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 166.945892f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 555.239899f) {
                                            if (x[0] <= 1.332411f) {
                                                if (x[5] <= 465.563934f) {
                                                    if (x[0] <= 1.205555f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 238.106941f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 261.841141f) {
                                                    if (x[0] <= 1.385545f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 245.257034f) {
                                                if (x[6] <= 69.377491f) {
                                                    if (x[4] <= 99.208614f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 259.555801f) {
                                                    votes[2] += 1;
                                                } else {
                                                    if (x[6] <= 50.447138f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.393381f) {
                                        if (x[3] <= 393.852646f) {
                                            if (x[3] <= 347.412659f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[5] <= 484.042542f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 145.165390f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[1] += 1;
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
                            case 0: return "construction_dust";
                            case 1: return "humid_haze";
                            case 2: return "industrial_emissions";
                            case 3: return "regional_haze";
                            case 4: return "vehicle_combustion";
                            case 5: return "waste_burning";
                            default: return "unknown";
                        }
                    }
            };
        }
    }
}
