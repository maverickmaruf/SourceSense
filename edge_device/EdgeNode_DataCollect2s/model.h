#pragma once
#include <cstdint>

// Auto-generated 7-feature RandomForest (30 trees, 7 classes)
// Feature order: [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]
namespace Eloquent {
    namespace ML {
        namespace Port {
            class RandomForest {
                public:
                    int predict(float *x) {
                        uint16_t votes[7] = { 0 };
                        // tree #1
                        if (x[6] <= 84.939266f) {
                            if (x[2] <= 53.390429f) {
                                if (x[1] <= 30.500000f) {
                                    if (x[2] <= 34.422569f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[4] <= 216.024040f) {
                                            if (x[0] <= 1.880026f) {
                                                if (x[2] <= 44.027407f) {
                                                    if (x[6] <= 43.083555f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 135.583885f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 158.058319f) {
                                        if (x[5] <= 114.803528f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                }
                            } else {
                                if (x[0] <= 1.857113f) {
                                    if (x[5] <= 267.109451f) {
                                        if (x[4] <= 221.226364f) {
                                            if (x[3] <= 197.860725f) {
                                                if (x[4] <= 121.882599f) {
                                                    if (x[2] <= 231.555771f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 198.264923f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 90.278717f) {
                                                    if (x[3] <= 240.926170f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 70.432800f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 204.573982f) {
                                                if (x[1] <= 132.949440f) {
                                                    if (x[6] <= 37.683950f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 379.732452f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.362252f) {
                                                    if (x[1] <= 325.104980f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 445.369934f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 106.261940f) {
                                            if (x[3] <= 275.490021f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.380932f) {
                                                if (x[3] <= 334.319199f) {
                                                    if (x[0] <= 1.185935f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 152.609566f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 361.006943f) {
                                                    if (x[5] <= 318.174240f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 460.613586f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 159.908752f) {
                                        if (x[0] <= 1.980215f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[2] <= 173.410110f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[0] <= 1.894182f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #2
                        if (x[1] <= 30.314351f) {
                            if (x[6] <= 85.470753f) {
                                if (x[5] <= 199.478020f) {
                                    if (x[2] <= 56.896927f) {
                                        if (x[0] <= 1.895068f) {
                                            if (x[0] <= 1.458260f) {
                                                if (x[0] <= 1.438724f) {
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
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[4] <= 220.962402f) {
                                if (x[5] <= 228.890472f) {
                                    if (x[0] <= 1.791720f) {
                                        if (x[3] <= 223.452438f) {
                                            if (x[2] <= 234.245766f) {
                                                if (x[6] <= 84.999367f) {
                                                    if (x[3] <= 197.806938f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 188.018890f) {
                                                    if (x[0] <= 1.388891f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 221.985321f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.351509f) {
                                                if (x[0] <= 1.292616f) {
                                                    if (x[1] <= 126.529133f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 46.516729f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[2] <= 214.466652f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.980215f) {
                                            if (x[6] <= 74.410915f) {
                                                if (x[5] <= 138.358627f) {
                                                    if (x[2] <= 149.679787f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 407.261063f) {
                                        if (x[5] <= 393.763748f) {
                                            if (x[1] <= 119.909031f) {
                                                if (x[3] <= 205.677834f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 329.662613f) {
                                                    if (x[3] <= 184.627190f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 367.208572f) {
                                                if (x[0] <= 1.225307f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[5] <= 519.733337f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            } else {
                                if (x[2] <= 145.148720f) {
                                    if (x[6] <= 78.867840f) {
                                        if (x[2] <= 108.646370f) {
                                            if (x[0] <= 1.471753f) {
                                                if (x[3] <= 344.271942f) {
                                                    if (x[2] <= 86.915421f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 286.553360f) {
                                                if (x[2] <= 116.683029f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[4] <= 317.003922f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[6] <= 84.233391f) {
                                        if (x[3] <= 380.155380f) {
                                            if (x[5] <= 353.728287f) {
                                                if (x[4] <= 271.381577f) {
                                                    if (x[1] <= 97.529011f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 73.039177f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 282.239380f) {
                                                    if (x[0] <= 1.174390f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 248.122612f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 70.436760f) {
                                                if (x[3] <= 399.530304f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            }
                        }
                        // tree #3
                        if (x[2] <= 47.876881f) {
                            if (x[4] <= 221.307945f) {
                                if (x[5] <= 198.875122f) {
                                    if (x[3] <= 198.814102f) {
                                        if (x[1] <= 30.500000f) {
                                            if (x[4] <= 52.139944f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[0] <= 1.770252f) {
                                                    if (x[2] <= 27.670232f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 118.745205f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[6] <= 84.980587f) {
                                if (x[1] <= 126.005184f) {
                                    if (x[2] <= 184.980934f) {
                                        if (x[0] <= 1.889821f) {
                                            if (x[4] <= 219.293900f) {
                                                if (x[2] <= 99.471893f) {
                                                    if (x[5] <= 211.490967f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 181.270760f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 93.346977f) {
                                                    if (x[5] <= 362.693970f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 372.804169f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 62.098900f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[5] <= 166.320129f) {
                                                    if (x[3] <= 192.126091f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.817646f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[4] <= 250.876991f) {
                                        if (x[2] <= 254.705711f) {
                                            if (x[3] <= 382.998749f) {
                                                if (x[5] <= 245.329956f) {
                                                    if (x[5] <= 198.619621f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 225.247169f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 60.668030f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[1] <= 209.344841f) {
                                                    if (x[5] <= 247.870384f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.401043f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 535.511322f) {
                                            if (x[5] <= 340.392502f) {
                                                if (x[6] <= 73.079834f) {
                                                    if (x[3] <= 394.897720f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 319.672592f) {
                                                    if (x[6] <= 68.976757f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 276.318436f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #4
                        if (x[6] <= 84.984165f) {
                            if (x[3] <= 379.987930f) {
                                if (x[1] <= 30.143919f) {
                                    if (x[5] <= 198.894699f) {
                                        if (x[0] <= 2.030736f) {
                                            if (x[2] <= 36.936928f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[4] <= 211.204178f) {
                                                    if (x[6] <= 42.616188f) {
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
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.863138f) {
                                        if (x[5] <= 317.524689f) {
                                            if (x[4] <= 221.171112f) {
                                                if (x[5] <= 200.162819f) {
                                                    if (x[4] <= 68.899834f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 114.281128f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 175.865311f) {
                                                    if (x[6] <= 34.067715f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.166743f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.201809f) {
                                                if (x[1] <= 135.881332f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[0] <= 1.172359f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 108.741989f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[5] <= 616.185364f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.975258f) {
                                            if (x[1] <= 78.620319f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[4] <= 187.770935f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 412.601715f) {
                                    if (x[1] <= 158.195908f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[6] += 1;
                                    }
                                } else {
                                    if (x[3] <= 425.173691f) {
                                        votes[6] += 1;
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #5
                        if (x[6] <= 84.984165f) {
                            if (x[1] <= 30.168139f) {
                                if (x[2] <= 56.276798f) {
                                    if (x[4] <= 217.123055f) {
                                        if (x[1] <= 29.500000f) {
                                            if (x[0] <= 1.888391f) {
                                                if (x[0] <= 1.743522f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[5] <= 79.768730f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[0] <= 1.838300f) {
                                    if (x[4] <= 220.414040f) {
                                        if (x[2] <= 137.789719f) {
                                            if (x[0] <= 1.166875f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[1] <= 64.019482f) {
                                                    if (x[5] <= 200.300766f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 112.421036f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 190.147118f) {
                                                if (x[6] <= 79.231422f) {
                                                    if (x[0] <= 1.567157f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.324429f) {
                                                    if (x[0] <= 1.107881f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 188.588219f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 321.967728f) {
                                            if (x[2] <= 204.132095f) {
                                                if (x[0] <= 1.136224f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[3] <= 445.403290f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 407.867981f) {
                                                    if (x[0] <= 1.188921f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 356.247238f) {
                                                if (x[1] <= 204.592056f) {
                                                    if (x[0] <= 1.228552f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.441989f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.410456f) {
                                                    if (x[1] <= 168.094009f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.988699f) {
                                        if (x[4] <= 193.348961f) {
                                            if (x[1] <= 81.899704f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #6
                        if (x[2] <= 45.969040f) {
                            if (x[5] <= 200.537422f) {
                                if (x[1] <= 30.500000f) {
                                    if (x[3] <= 198.790916f) {
                                        if (x[6] <= 85.268593f) {
                                            if (x[5] <= 189.961060f) {
                                                if (x[1] <= 28.500000f) {
                                                    if (x[1] <= 16.058331f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 42.352472f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 33.286031f) {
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
                                    votes[4] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[0] <= 1.888818f) {
                                if (x[6] <= 84.980587f) {
                                    if (x[4] <= 221.226364f) {
                                        if (x[5] <= 200.160309f) {
                                            if (x[0] <= 1.565766f) {
                                                if (x[4] <= 70.527653f) {
                                                    if (x[2] <= 233.534599f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 237.613380f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 53.452698f) {
                                                    if (x[3] <= 92.832348f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 157.351524f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 412.353317f) {
                                                if (x[1] <= 64.155575f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 210.068810f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 380.739166f) {
                                            if (x[5] <= 312.339020f) {
                                                if (x[2] <= 296.685211f) {
                                                    if (x[3] <= 94.073868f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 307.177536f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 190.512993f) {
                                                    if (x[4] <= 380.424347f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 515.758667f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 65.629089f) {
                                                if (x[0] <= 1.332840f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 324.225464f) {
                                                    if (x[5] <= 264.870384f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[1] <= 44.229912f) {
                                    if (x[0] <= 2.130146f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[2] <= 130.381821f) {
                                        votes[1] += 1;
                                    } else {
                                        if (x[3] <= 229.702339f) {
                                            if (x[2] <= 167.640175f) {
                                                if (x[6] <= 52.926552f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #7
                        if (x[1] <= 30.143919f) {
                            if (x[6] <= 85.375206f) {
                                if (x[5] <= 199.294449f) {
                                    if (x[0] <= 2.077329f) {
                                        if (x[1] <= 29.395138f) {
                                            if (x[2] <= 36.861622f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[0] <= 1.490537f) {
                                                    if (x[3] <= 126.353477f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[1] <= 122.199551f) {
                                if (x[0] <= 1.889379f) {
                                    if (x[3] <= 198.289330f) {
                                        if (x[1] <= 74.111809f) {
                                            if (x[1] <= 47.185404f) {
                                                if (x[3] <= 62.173727f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[3] <= 92.974380f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 84.958046f) {
                                                    if (x[5] <= 202.160301f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 84.911526f) {
                                                if (x[6] <= 72.237114f) {
                                                    if (x[0] <= 1.558956f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 79.804638f) {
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
                                        if (x[3] <= 380.531067f) {
                                            if (x[6] <= 82.549622f) {
                                                if (x[3] <= 203.393021f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[0] <= 1.666439f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 447.589493f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.980215f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[3] <= 321.917480f) {
                                    if (x[5] <= 321.645325f) {
                                        if (x[3] <= 194.189857f) {
                                            if (x[2] <= 371.146255f) {
                                                if (x[6] <= 85.116119f) {
                                                    if (x[0] <= 1.726949f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 234.951897f) {
                                                    if (x[0] <= 1.762453f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 306.199966f) {
                                                if (x[0] <= 1.675290f) {
                                                    if (x[0] <= 1.152953f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 435.185638f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[0] <= 1.376522f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 723.979523f) {
                                            if (x[0] <= 1.341025f) {
                                                if (x[5] <= 402.033844f) {
                                                    if (x[6] <= 47.016521f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 42.854328f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.510197f) {
                                                    if (x[1] <= 173.347641f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 364.265884f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                } else {
                                    if (x[1] <= 172.896408f) {
                                        if (x[6] <= 56.197861f) {
                                            if (x[1] <= 147.748978f) {
                                                if (x[3] <= 380.794510f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 413.491135f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 238.152412f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.528742f) {
                                            if (x[3] <= 378.020950f) {
                                                if (x[5] <= 300.330215f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[5] <= 481.139359f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 161.473320f) {
                                                    if (x[3] <= 455.957489f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #8
                        if (x[0] <= 1.890895f) {
                            if (x[6] <= 84.984165f) {
                                if (x[3] <= 380.935883f) {
                                    if (x[1] <= 30.500000f) {
                                        if (x[3] <= 197.082512f) {
                                            if (x[1] <= 28.500000f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[4] <= 186.173264f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 190.669067f) {
                                            if (x[5] <= 200.898338f) {
                                                if (x[6] <= 79.959423f) {
                                                    if (x[4] <= 220.308525f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 303.223114f) {
                                                    if (x[1] <= 91.930279f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 380.910172f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 302.958130f) {
                                                if (x[1] <= 133.531860f) {
                                                    if (x[5] <= 329.939423f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 185.640099f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 122.837330f) {
                                                    if (x[5] <= 253.606560f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 297.039337f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[6] <= 72.609051f) {
                                        if (x[3] <= 434.599792f) {
                                            if (x[5] <= 257.751640f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[2] <= 246.051888f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[2] <= 54.134096f) {
                                votes[0] += 1;
                            } else {
                                if (x[1] <= 86.074528f) {
                                    if (x[1] <= 81.759148f) {
                                        if (x[0] <= 2.028070f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        }
                        // tree #9
                        if (x[1] <= 30.143919f) {
                            if (x[2] <= 56.762537f) {
                                if (x[1] <= 26.425301f) {
                                    if (x[6] <= 85.375206f) {
                                        if (x[3] <= 196.756424f) {
                                            if (x[5] <= 194.925179f) {
                                                if (x[0] <= 1.914731f) {
                                                    if (x[2] <= 38.642208f) {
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
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[3] <= 120.151382f) {
                                        if (x[2] <= 41.496965f) {
                                            if (x[4] <= 111.377525f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 74.541859f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.506571f) {
                                            if (x[6] <= 70.069408f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 168.958336f) {
                                                votes[2] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[6] <= 84.980587f) {
                                if (x[0] <= 1.838300f) {
                                    if (x[3] <= 380.352097f) {
                                        if (x[3] <= 199.967918f) {
                                            if (x[5] <= 200.898338f) {
                                                if (x[4] <= 220.197784f) {
                                                    if (x[2] <= 311.636688f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 276.755219f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.207590f) {
                                                    if (x[6] <= 60.395885f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 97.837616f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 73.067215f) {
                                                if (x[1] <= 120.016319f) {
                                                    if (x[0] <= 1.666679f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 301.717850f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 238.224693f) {
                                                    if (x[3] <= 232.924911f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 313.916824f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 406.067230f) {
                                            if (x[4] <= 286.053711f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 80.251392f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[3] <= 435.440536f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 235.011993f) {
                                        if (x[2] <= 88.620296f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[3] <= 53.500074f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[3] <= 140.018547f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[5] <= 50.374430f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #10
                        if (x[3] <= 380.484451f) {
                            if (x[4] <= 234.277786f) {
                                if (x[0] <= 1.890895f) {
                                    if (x[2] <= 47.718620f) {
                                        if (x[2] <= 39.842136f) {
                                            if (x[3] <= 198.707977f) {
                                                if (x[5] <= 56.560951f) {
                                                    if (x[6] <= 80.354908f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 61.181965f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 84.604351f) {
                                                if (x[4] <= 171.226631f) {
                                                    if (x[1] <= 29.500000f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.517335f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 84.980587f) {
                                            if (x[5] <= 204.269585f) {
                                                if (x[1] <= 78.491516f) {
                                                    if (x[0] <= 1.651907f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 199.910156f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.408646f) {
                                                    if (x[2] <= 105.443954f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 73.365017f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    if (x[1] <= 23.264889f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[6] <= 78.625572f) {
                                            if (x[4] <= 53.272964f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[0] <= 1.981414f) {
                                                    if (x[3] <= 141.930824f) {
                                                        votes[1] += 1;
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
                                    }
                                }
                            } else {
                                if (x[5] <= 328.293854f) {
                                    if (x[4] <= 276.755219f) {
                                        if (x[6] <= 78.201405f) {
                                            if (x[0] <= 1.871391f) {
                                                if (x[0] <= 1.378305f) {
                                                    if (x[0] <= 1.257555f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 246.195641f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[4] <= 475.378067f) {
                                            if (x[2] <= 172.477280f) {
                                                if (x[6] <= 70.273048f) {
                                                    if (x[2] <= 138.126282f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 74.265896f) {
                                                    if (x[5] <= 279.907745f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 501.174713f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 718.918243f) {
                                        if (x[0] <= 1.370086f) {
                                            if (x[3] <= 191.864105f) {
                                                if (x[6] <= 44.884903f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 43.343330f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[3] <= 269.501266f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 190.631592f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[0] <= 1.509854f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 780.490479f) {
                                            votes[3] += 1;
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[4] <= 455.988968f) {
                                if (x[1] <= 82.446819f) {
                                    votes[6] += 1;
                                } else {
                                    if (x[5] <= 258.441063f) {
                                        if (x[4] <= 223.697411f) {
                                            votes[6] += 1;
                                        } else {
                                            if (x[2] <= 196.701935f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[2] <= 265.769836f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            } else {
                                votes[6] += 1;
                            }
                        }
                        // tree #11
                        if (x[1] <= 30.143919f) {
                            if (x[3] <= 200.034164f) {
                                if (x[6] <= 85.470753f) {
                                    if (x[6] <= 42.446913f) {
                                        if (x[2] <= 48.264593f) {
                                            if (x[5] <= 181.645401f) {
                                                if (x[0] <= 1.736899f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 29.500000f) {
                                            if (x[1] <= 25.208606f) {
                                                if (x[6] <= 64.006033f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[0] <= 1.855181f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 58.767742f) {
                                                    if (x[2] <= 44.531183f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.717412f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[1] <= 145.038872f) {
                                if (x[5] <= 234.387428f) {
                                    if (x[6] <= 84.898651f) {
                                        if (x[1] <= 53.014856f) {
                                            if (x[3] <= 202.332726f) {
                                                if (x[3] <= 65.060326f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[2] <= 96.065456f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.797904f) {
                                                if (x[6] <= 79.804638f) {
                                                    if (x[4] <= 221.226364f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 125.313740f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 243.990631f) {
                                                    if (x[0] <= 1.926688f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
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
                                    if (x[4] <= 312.966034f) {
                                        if (x[5] <= 372.276108f) {
                                            if (x[1] <= 119.871483f) {
                                                if (x[3] <= 241.769783f) {
                                                    if (x[3] <= 126.246422f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 363.612854f) {
                                                if (x[0] <= 1.296706f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[2] <= 144.232002f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 296.356445f) {
                                            votes[5] += 1;
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[6] <= 84.543884f) {
                                    if (x[0] <= 1.388686f) {
                                        if (x[3] <= 332.327393f) {
                                            if (x[3] <= 181.717766f) {
                                                if (x[5] <= 199.944038f) {
                                                    if (x[4] <= 217.909630f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 283.655960f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 446.967392f) {
                                                    if (x[1] <= 205.850464f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 385.223938f) {
                                                if (x[0] <= 1.189309f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[5] <= 216.571671f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 229.889267f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[5] <= 166.068565f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 225.387993f) {
                                            if (x[2] <= 342.633911f) {
                                                if (x[4] <= 243.259468f) {
                                                    if (x[0] <= 1.518585f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 269.257309f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 230.376465f) {
                                                    if (x[1] <= 208.265411f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 204.409821f) {
                                                if (x[4] <= 251.930893f) {
                                                    if (x[2] <= 424.869751f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 53.836184f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 319.597198f) {
                                                    if (x[5] <= 383.020691f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 357.442825f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        }
                        // tree #12
                        if (x[2] <= 53.195238f) {
                            if (x[5] <= 198.674828f) {
                                if (x[6] <= 85.204765f) {
                                    if (x[6] <= 31.842842f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[3] <= 198.832840f) {
                                            if (x[1] <= 30.500000f) {
                                                if (x[0] <= 1.914236f) {
                                                    if (x[3] <= 54.098995f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 141.662552f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[6] <= 84.898540f) {
                                if (x[3] <= 377.954926f) {
                                    if (x[4] <= 220.689613f) {
                                        if (x[5] <= 235.120461f) {
                                            if (x[3] <= 199.804214f) {
                                                if (x[0] <= 1.892213f) {
                                                    if (x[2] <= 232.076363f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 148.545891f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.570608f) {
                                                    if (x[1] <= 123.959267f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 240.912033f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 99.457745f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[5] <= 419.105911f) {
                                                    if (x[5] <= 320.091049f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.211433f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 311.517624f) {
                                            if (x[0] <= 1.882665f) {
                                                if (x[0] <= 1.187324f) {
                                                    if (x[2] <= 209.388405f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 88.935955f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 190.901390f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 427.281586f) {
                                                if (x[2] <= 174.638458f) {
                                                    if (x[3] <= 254.428062f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 191.241203f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 520.893311f) {
                                                    if (x[1] <= 152.440018f) {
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
                                    if (x[3] <= 414.862228f) {
                                        if (x[1] <= 150.801132f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[4] <= 302.099426f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 435.694366f) {
                                            votes[6] += 1;
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #13
                        if (x[6] <= 84.984165f) {
                            if (x[1] <= 30.143919f) {
                                if (x[0] <= 2.026775f) {
                                    if (x[3] <= 197.554001f) {
                                        if (x[5] <= 189.484894f) {
                                            if (x[4] <= 82.126091f) {
                                                if (x[4] <= 78.236237f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[2] <= 35.704401f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[0] <= 1.838162f) {
                                    if (x[0] <= 1.241425f) {
                                        if (x[2] <= 153.786476f) {
                                            if (x[3] <= 419.629807f) {
                                                if (x[3] <= 124.246628f) {
                                                    if (x[3] <= 77.663761f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 121.667324f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.111736f) {
                                                if (x[5] <= 237.644783f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 349.133636f) {
                                                    if (x[4] <= 228.829544f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 405.384354f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 320.975220f) {
                                            if (x[3] <= 189.902000f) {
                                                if (x[1] <= 81.009254f) {
                                                    if (x[4] <= 228.091606f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 220.171036f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 102.730778f) {
                                                    if (x[4] <= 127.284679f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 106.812061f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 379.733215f) {
                                                if (x[0] <= 1.296432f) {
                                                    if (x[3] <= 215.070496f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 114.457710f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 160.941719f) {
                                        if (x[1] <= 69.256054f) {
                                            if (x[4] <= 116.141327f) {
                                                if (x[6] <= 64.594902f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 235.083511f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #14
                        if (x[0] <= 1.888841f) {
                            if (x[6] <= 84.984165f) {
                                if (x[3] <= 359.643539f) {
                                    if (x[4] <= 220.442863f) {
                                        if (x[1] <= 30.500000f) {
                                            if (x[4] <= 82.192768f) {
                                                if (x[1] <= 22.064325f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[3] <= 101.359631f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 28.500000f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[0] <= 1.501135f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 119.008682f) {
                                                if (x[0] <= 1.567651f) {
                                                    if (x[5] <= 209.269394f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 238.787987f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 200.625214f) {
                                                    if (x[3] <= 69.671646f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 317.895798f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 361.836197f) {
                                            if (x[2] <= 148.445900f) {
                                                if (x[3] <= 94.073868f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[2] <= 80.280308f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 508.390579f) {
                                                    if (x[6] <= 63.344889f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 318.090683f) {
                                                if (x[2] <= 413.744110f) {
                                                    if (x[5] <= 574.354645f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 167.434601f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 51.642942f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.467179f) {
                                        if (x[6] <= 65.523361f) {
                                            if (x[5] <= 274.046783f) {
                                                if (x[4] <= 159.599136f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[0] <= 1.221789f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 146.659859f) {
                                                    if (x[3] <= 482.020096f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 138.947632f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[3] <= 441.012802f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[2] <= 50.750992f) {
                                votes[0] += 1;
                            } else {
                                if (x[2] <= 86.662655f) {
                                    if (x[1] <= 30.964895f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[3] <= 236.219238f) {
                                        if (x[2] <= 167.522247f) {
                                            if (x[6] <= 72.866482f) {
                                                if (x[0] <= 2.003969f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            }
                        }
                        // tree #15
                        if (x[1] <= 30.143919f) {
                            if (x[2] <= 56.762537f) {
                                if (x[6] <= 85.268593f) {
                                    if (x[2] <= 34.422569f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[5] <= 181.760666f) {
                                            if (x[3] <= 104.898460f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[0] <= 1.794920f) {
                                                    if (x[1] <= 28.187429f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 191.308327f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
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
                            if (x[4] <= 223.006836f) {
                                if (x[6] <= 84.980587f) {
                                    if (x[5] <= 231.108505f) {
                                        if (x[0] <= 1.892213f) {
                                            if (x[6] <= 78.583485f) {
                                                if (x[0] <= 1.553414f) {
                                                    if (x[0] <= 1.127013f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 81.261169f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 79.959423f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 38.595732f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[0] <= 1.946102f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 121.343052f) {
                                            if (x[3] <= 384.411606f) {
                                                if (x[1] <= 64.361412f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[5] <= 388.620285f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.238688f) {
                                                if (x[3] <= 194.370125f) {
                                                    if (x[1] <= 247.906746f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 362.137375f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 314.905640f) {
                                                    if (x[4] <= 92.738941f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 393.080978f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 340.308670f) {
                                    if (x[0] <= 1.737413f) {
                                        if (x[2] <= 210.028976f) {
                                            if (x[3] <= 428.227295f) {
                                                if (x[6] <= 79.661667f) {
                                                    if (x[1] <= 156.831337f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.256620f) {
                                                if (x[1] <= 202.310333f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[3] <= 420.981552f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 332.224640f) {
                                                    if (x[4] <= 310.322418f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 179.247742f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.368743f) {
                                        if (x[6] <= 35.315290f) {
                                            votes[6] += 1;
                                        } else {
                                            if (x[5] <= 765.322571f) {
                                                if (x[0] <= 1.165065f) {
                                                    if (x[1] <= 194.590912f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 293.150848f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 40.389380f) {
                                            votes[3] += 1;
                                        } else {
                                            if (x[5] <= 437.978317f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[3] <= 282.239380f) {
                                                    if (x[3] <= 184.777313f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        }
                        // tree #16
                        if (x[1] <= 30.168139f) {
                            if (x[0] <= 2.030736f) {
                                if (x[1] <= 14.500000f) {
                                    if (x[6] <= 83.468102f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.458260f) {
                                        if (x[6] <= 85.236649f) {
                                            if (x[2] <= 35.473392f) {
                                                if (x[4] <= 204.379501f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 163.070496f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 85.375206f) {
                                            if (x[5] <= 189.961060f) {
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
                                votes[1] += 1;
                            }
                        } else {
                            if (x[5] <= 228.954849f) {
                                if (x[3] <= 213.886108f) {
                                    if (x[6] <= 84.999367f) {
                                        if (x[4] <= 220.523628f) {
                                            if (x[0] <= 1.877227f) {
                                                if (x[3] <= 199.910156f) {
                                                    if (x[6] <= 79.231422f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 82.001690f) {
                                                    if (x[5] <= 64.052856f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.639055f) {
                                                if (x[5] <= 71.183392f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[6] <= 66.969414f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 257.674255f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[2] <= 153.803757f) {
                                        if (x[3] <= 384.116928f) {
                                            if (x[3] <= 225.473625f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[3] <= 249.112488f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[6] <= 63.148327f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 74.597542f) {
                                            if (x[0] <= 1.638674f) {
                                                if (x[2] <= 397.531570f) {
                                                    if (x[0] <= 1.348453f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 338.229584f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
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
                                if (x[5] <= 610.185974f) {
                                    if (x[0] <= 1.256826f) {
                                        if (x[2] <= 111.754906f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[6] <= 63.553740f) {
                                                if (x[6] <= 45.116114f) {
                                                    if (x[5] <= 319.822067f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 203.425957f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 317.526123f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[1] <= 221.384926f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 173.738640f) {
                                            if (x[5] <= 328.878021f) {
                                                if (x[2] <= 151.609329f) {
                                                    if (x[1] <= 69.339149f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 138.312729f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 384.562027f) {
                                                if (x[4] <= 382.228790f) {
                                                    if (x[5] <= 321.274353f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 309.704239f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 160.929375f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 392.723633f) {
                                        if (x[5] <= 721.483551f) {
                                            if (x[3] <= 246.125175f) {
                                                if (x[1] <= 208.655090f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[6] <= 59.316454f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 670.428162f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            }
                        }
                        // tree #17
                        if (x[2] <= 47.665989f) {
                            if (x[6] <= 85.268593f) {
                                if (x[4] <= 232.110489f) {
                                    if (x[2] <= 39.753624f) {
                                        if (x[2] <= 38.642208f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 30.500000f) {
                                            if (x[5] <= 100.503918f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[1] <= 26.500000f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[4] <= 121.962025f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 296.445480f) {
                                if (x[6] <= 84.957935f) {
                                    if (x[3] <= 202.402313f) {
                                        if (x[0] <= 1.858779f) {
                                            if (x[5] <= 200.160309f) {
                                                if (x[1] <= 81.009254f) {
                                                    if (x[2] <= 53.343077f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 208.258438f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 225.127419f) {
                                                    if (x[5] <= 228.560188f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 140.191231f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.889821f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[5] <= 37.946833f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[0] <= 1.916252f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 234.617966f) {
                                            if (x[0] <= 1.632739f) {
                                                if (x[2] <= 121.033871f) {
                                                    if (x[1] <= 75.440147f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 152.319183f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 122.887306f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 389.623306f) {
                                                if (x[1] <= 196.021729f) {
                                                    if (x[2] <= 214.354507f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 289.292313f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 122.948074f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[5] <= 212.436089f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[5] <= 622.036041f) {
                                    if (x[0] <= 1.467674f) {
                                        if (x[3] <= 292.332611f) {
                                            if (x[3] <= 151.002937f) {
                                                if (x[1] <= 253.782173f) {
                                                    if (x[6] <= 61.799273f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 51.089949f) {
                                                    if (x[2] <= 320.668625f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 490.703201f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 377.513824f) {
                                                if (x[4] <= 219.443558f) {
                                                    if (x[3] <= 344.953247f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 444.438126f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 38.714338f) {
                                                    if (x[0] <= 1.272277f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 312.115631f) {
                                            if (x[5] <= 346.701523f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[2] <= 204.107414f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 760.928986f) {
                                        if (x[0] <= 1.265173f) {
                                            if (x[5] <= 685.139160f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 280.173447f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        }
                        // tree #18
                        if (x[1] <= 30.143919f) {
                            if (x[4] <= 219.495956f) {
                                if (x[2] <= 56.762537f) {
                                    if (x[6] <= 85.268593f) {
                                        if (x[0] <= 1.914236f) {
                                            if (x[0] <= 1.746468f) {
                                                if (x[2] <= 40.671175f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[5] <= 154.377174f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 42.616188f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                votes[5] += 1;
                            }
                        } else {
                            if (x[3] <= 382.185883f) {
                                if (x[3] <= 222.783257f) {
                                    if (x[6] <= 85.051071f) {
                                        if (x[1] <= 126.388557f) {
                                            if (x[2] <= 181.650803f) {
                                                if (x[2] <= 101.491306f) {
                                                    if (x[4] <= 222.583038f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 80.042278f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 188.362572f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[5] <= 102.992111f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 78.512936f) {
                                                if (x[2] <= 263.842850f) {
                                                    if (x[6] <= 74.197445f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 379.405075f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.324082f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[5] <= 322.037735f) {
                                        if (x[1] <= 102.877937f) {
                                            if (x[2] <= 125.293037f) {
                                                if (x[1] <= 61.072304f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 292.672699f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 222.248238f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 269.067108f) {
                                                if (x[3] <= 247.041748f) {
                                                    if (x[5] <= 231.750549f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 345.893600f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 151.280235f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 310.830032f) {
                                            if (x[1] <= 204.128471f) {
                                                if (x[0] <= 1.314799f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[5] <= 523.507339f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 731.037079f) {
                                                    if (x[0] <= 1.409835f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 549.016052f) {
                                                if (x[0] <= 1.251389f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[0] <= 1.353921f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 405.291901f) {
                                    if (x[6] <= 62.521124f) {
                                        votes[6] += 1;
                                    } else {
                                        votes[6] += 1;
                                    }
                                } else {
                                    if (x[3] <= 434.599792f) {
                                        votes[6] += 1;
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            }
                        }
                        // tree #19
                        if (x[2] <= 47.665989f) {
                            if (x[6] <= 85.236649f) {
                                if (x[5] <= 199.174416f) {
                                    if (x[2] <= 41.149954f) {
                                        if (x[0] <= 1.252951f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[3] <= 196.431770f) {
                                                if (x[1] <= 27.500000f) {
                                                    if (x[4] <= 82.288601f) {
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
                                        if (x[3] <= 135.980644f) {
                                            if (x[5] <= 115.243191f) {
                                                if (x[1] <= 30.000000f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 130.608543f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 235.120461f) {
                                if (x[4] <= 248.803024f) {
                                    if (x[6] <= 84.980587f) {
                                        if (x[0] <= 1.877227f) {
                                            if (x[2] <= 237.613380f) {
                                                if (x[3] <= 199.993217f) {
                                                    if (x[4] <= 220.308525f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 430.778564f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 162.996468f) {
                                                    if (x[0] <= 1.572263f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 293.744522f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.986370f) {
                                                if (x[5] <= 98.362896f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[3] <= 407.296951f) {
                                        if (x[2] <= 154.287117f) {
                                            if (x[6] <= 67.598213f) {
                                                if (x[1] <= 52.513611f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[2] <= 87.079018f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 129.636177f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 105.076435f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[2] <= 484.204376f) {
                                                    if (x[6] <= 73.023495f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            } else {
                                if (x[0] <= 1.252768f) {
                                    if (x[0] <= 1.179900f) {
                                        if (x[6] <= 53.193392f) {
                                            if (x[0] <= 1.109876f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[6] <= 41.586594f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[4] <= 223.990463f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 187.351830f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[5] <= 319.243286f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 509.818039f) {
                                            if (x[3] <= 317.045380f) {
                                                if (x[5] <= 343.773193f) {
                                                    if (x[4] <= 233.585953f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 400.092697f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 343.083054f) {
                                                if (x[4] <= 256.961792f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 388.122375f) {
                                        if (x[3] <= 380.889450f) {
                                            if (x[5] <= 320.975220f) {
                                                if (x[5] <= 256.407066f) {
                                                    if (x[2] <= 249.706497f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 112.393368f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 572.477509f) {
                                                    if (x[1] <= 213.655838f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 311.947525f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 201.888023f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 418.953247f) {
                                            if (x[2] <= 186.153183f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[6] <= 61.397968f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #20
                        if (x[1] <= 30.143919f) {
                            if (x[0] <= 2.074039f) {
                                if (x[6] <= 85.375206f) {
                                    if (x[0] <= 1.359204f) {
                                        if (x[1] <= 26.425301f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.490509f) {
                                            if (x[4] <= 201.612175f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 42.493164f) {
                                                if (x[2] <= 38.470932f) {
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
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[3] <= 319.989670f) {
                                if (x[5] <= 318.174240f) {
                                    if (x[6] <= 84.999256f) {
                                        if (x[2] <= 124.114288f) {
                                            if (x[0] <= 1.883190f) {
                                                if (x[4] <= 223.295776f) {
                                                    if (x[5] <= 215.389664f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.466462f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 38.521660f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 271.381577f) {
                                                if (x[6] <= 80.011803f) {
                                                    if (x[0] <= 1.697107f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 292.906021f) {
                                                    if (x[1] <= 293.785934f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[5] <= 538.647644f) {
                                        if (x[3] <= 199.157913f) {
                                            if (x[0] <= 1.364614f) {
                                                if (x[5] <= 395.067703f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[4] <= 216.923492f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.539820f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 108.528347f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[2] <= 337.871918f) {
                                                    if (x[4] <= 291.582550f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 51.296877f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 194.402184f) {
                                            if (x[0] <= 1.238040f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[5] <= 578.482056f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.262158f) {
                                                if (x[4] <= 256.445236f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.341808f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[1] <= 151.475029f) {
                                    if (x[3] <= 419.031799f) {
                                        if (x[3] <= 354.685074f) {
                                            if (x[5] <= 247.119026f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.332840f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        votes[6] += 1;
                                    }
                                } else {
                                    if (x[6] <= 42.039894f) {
                                        if (x[4] <= 128.276508f) {
                                            votes[6] += 1;
                                        } else {
                                            if (x[5] <= 267.380264f) {
                                                if (x[5] <= 175.721519f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 369.488144f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.486399f) {
                                            if (x[6] <= 46.818224f) {
                                                if (x[3] <= 428.321594f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.246109f) {
                                                    if (x[6] <= 70.559525f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 335.414764f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #21
                        if (x[3] <= 387.349976f) {
                            if (x[6] <= 85.002834f) {
                                if (x[5] <= 319.865616f) {
                                    if (x[1] <= 30.143919f) {
                                        if (x[4] <= 218.884033f) {
                                            if (x[1] <= 26.300391f) {
                                                if (x[2] <= 47.308037f) {
                                                    if (x[0] <= 1.893776f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 57.794582f) {
                                                    if (x[6] <= 51.575672f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.755201f) {
                                            if (x[3] <= 200.419243f) {
                                                if (x[4] <= 220.197784f) {
                                                    if (x[0] <= 1.552922f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.444721f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 212.997620f) {
                                                    if (x[1] <= 120.006668f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 214.898499f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.877227f) {
                                                if (x[5] <= 128.881245f) {
                                                    if (x[2] <= 159.751976f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 82.153103f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[5] <= 136.333397f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[6] <= 49.130239f) {
                                        if (x[0] <= 1.380932f) {
                                            if (x[3] <= 119.008457f) {
                                                if (x[4] <= 248.055550f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 661.942413f) {
                                                    if (x[5] <= 424.193680f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 279.874619f) {
                                                if (x[2] <= 166.378471f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 317.411484f) {
                                            if (x[3] <= 199.773918f) {
                                                if (x[0] <= 1.314403f) {
                                                    if (x[0] <= 1.233602f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 287.566010f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 60.120737f) {
                                                    if (x[4] <= 226.381790f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 68.758583f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 176.304565f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[1] <= 84.680183f) {
                                votes[6] += 1;
                            } else {
                                if (x[2] <= 165.985054f) {
                                    if (x[6] <= 42.675907f) {
                                        votes[6] += 1;
                                    } else {
                                        votes[6] += 1;
                                    }
                                } else {
                                    if (x[6] <= 69.410835f) {
                                        votes[6] += 1;
                                    } else {
                                        if (x[5] <= 275.203445f) {
                                            votes[6] += 1;
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #22
                        if (x[2] <= 53.195238f) {
                            if (x[4] <= 220.409592f) {
                                if (x[1] <= 30.500000f) {
                                    if (x[6] <= 85.343262f) {
                                        if (x[0] <= 1.889368f) {
                                            if (x[0] <= 1.745735f) {
                                                if (x[5] <= 194.328033f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 78.613167f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.452749f) {
                                        if (x[1] <= 36.271938f) {
                                            if (x[0] <= 1.315726f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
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
                            if (x[6] <= 84.999256f) {
                                if (x[0] <= 1.787413f) {
                                    if (x[5] <= 272.367996f) {
                                        if (x[4] <= 219.283356f) {
                                            if (x[5] <= 200.162819f) {
                                                if (x[0] <= 1.575969f) {
                                                    if (x[5] <= 62.399889f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 135.871246f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 337.827164f) {
                                                    if (x[0] <= 1.458751f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 311.687775f) {
                                                if (x[0] <= 1.371418f) {
                                                    if (x[1] <= 195.857712f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 152.556206f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.157379f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[2] <= 210.198807f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 361.923325f) {
                                            if (x[4] <= 390.288803f) {
                                                if (x[1] <= 338.973907f) {
                                                    if (x[5] <= 335.406113f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 428.710693f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 427.936081f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 412.663025f) {
                                                if (x[5] <= 441.024200f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.983836f) {
                                        if (x[2] <= 163.599419f) {
                                            if (x[1] <= 48.685404f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[3] <= 141.916031f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 228.979248f) {
                                                if (x[0] <= 1.857660f) {
                                                    votes[1] += 1;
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
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #23
                        if (x[6] <= 84.984165f) {
                            if (x[4] <= 220.414040f) {
                                if (x[2] <= 53.415335f) {
                                    if (x[6] <= 31.842842f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[0] <= 1.234939f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[2] <= 42.394590f) {
                                                if (x[2] <= 38.496899f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[1] <= 23.500000f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 30.500000f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[2] <= 46.991873f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 235.120461f) {
                                        if (x[3] <= 201.460526f) {
                                            if (x[2] <= 188.378067f) {
                                                if (x[5] <= 200.162819f) {
                                                    if (x[0] <= 1.889379f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 116.038006f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 130.535706f) {
                                                    if (x[5] <= 101.282394f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.713829f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.575605f) {
                                                if (x[3] <= 353.757278f) {
                                                    if (x[4] <= 120.700783f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.216617f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 82.645725f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[2] <= 297.616806f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 119.876881f) {
                                            if (x[2] <= 102.555408f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[3] <= 312.456894f) {
                                                    if (x[0] <= 1.575569f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.251474f) {
                                                if (x[2] <= 202.078911f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[2] <= 250.124496f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 398.958771f) {
                                                    if (x[0] <= 1.527125f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 618.083160f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[3] <= 388.202347f) {
                                    if (x[0] <= 1.895158f) {
                                        if (x[1] <= 112.961678f) {
                                            if (x[4] <= 296.443253f) {
                                                if (x[2] <= 148.104309f) {
                                                    if (x[3] <= 100.403191f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 270.781326f) {
                                                    if (x[2] <= 125.757698f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.413321f) {
                                                if (x[2] <= 325.163773f) {
                                                    if (x[4] <= 390.987015f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 319.362946f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 340.308670f) {
                                                    if (x[4] <= 451.353745f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 231.888718f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 59.077206f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 136.782486f) {
                                        if (x[2] <= 289.643005f) {
                                            votes[6] += 1;
                                        } else {
                                            votes[6] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 146.949654f) {
                                            if (x[4] <= 298.564301f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 435.440536f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #24
                        if (x[6] <= 84.984165f) {
                            if (x[0] <= 1.890895f) {
                                if (x[4] <= 220.411018f) {
                                    if (x[2] <= 49.703289f) {
                                        if (x[4] <= 174.275780f) {
                                            if (x[1] <= 30.500000f) {
                                                if (x[1] <= 28.500000f) {
                                                    if (x[5] <= 77.804943f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 75.819920f) {
                                                if (x[5] <= 55.684914f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 133.684273f) {
                                            if (x[3] <= 197.615456f) {
                                                if (x[0] <= 1.802915f) {
                                                    if (x[2] <= 53.123545f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 391.280701f) {
                                                    if (x[0] <= 1.437316f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 369.717987f) {
                                                if (x[1] <= 194.015305f) {
                                                    if (x[3] <= 199.902054f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 204.697365f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 406.889114f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 147.872650f) {
                                        if (x[5] <= 328.878021f) {
                                            if (x[4] <= 255.717392f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[3] <= 383.677094f) {
                                                    if (x[3] <= 127.400105f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 350.566422f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 386.607544f) {
                                            if (x[5] <= 312.339020f) {
                                                if (x[5] <= 171.470421f) {
                                                    if (x[4] <= 295.626465f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 199.854729f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 282.239380f) {
                                                    if (x[1] <= 172.819603f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 201.973999f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 240.985893f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[4] <= 84.400383f) {
                                    if (x[0] <= 1.978862f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[5] <= 62.203264f) {
                                        if (x[2] <= 171.243141f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 24.848822f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[4] <= 255.014626f) {
                                                if (x[0] <= 1.980215f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #25
                        if (x[1] <= 30.168139f) {
                            if (x[2] <= 56.762537f) {
                                if (x[6] <= 85.236649f) {
                                    if (x[1] <= 29.395138f) {
                                        if (x[2] <= 38.521208f) {
                                            if (x[1] <= 25.002493f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 79.871498f) {
                                                if (x[2] <= 42.316885f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.826571f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[1] += 1;
                            }
                        } else {
                            if (x[6] <= 84.980587f) {
                                if (x[5] <= 235.120461f) {
                                    if (x[3] <= 201.221161f) {
                                        if (x[2] <= 187.982323f) {
                                            if (x[5] <= 199.423843f) {
                                                if (x[2] <= 84.045902f) {
                                                    if (x[3] <= 89.968967f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 220.187241f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 140.230865f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.630025f) {
                                                if (x[4] <= 218.829201f) {
                                                    if (x[5] <= 178.643425f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 426.960190f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 256.508095f) {
                                                    if (x[6] <= 76.593998f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 177.983414f) {
                                            if (x[4] <= 234.915604f) {
                                                if (x[3] <= 254.676353f) {
                                                    if (x[2] <= 119.143715f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 47.262417f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 145.059441f) {
                                                    if (x[5] <= 205.697380f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 337.770798f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 381.638458f) {
                                                if (x[4] <= 325.397232f) {
                                                    if (x[4] <= 169.551643f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 394.903778f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 210.696129f) {
                                                    if (x[6] <= 67.623947f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 117.602459f) {
                                        if (x[0] <= 1.495449f) {
                                            if (x[3] <= 419.031799f) {
                                                if (x[6] <= 66.448021f) {
                                                    if (x[3] <= 266.850357f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 46.317299f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.450341f) {
                                            if (x[4] <= 278.378952f) {
                                                if (x[2] <= 443.544617f) {
                                                    if (x[3] <= 326.888474f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 503.403015f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 321.669571f) {
                                                    if (x[4] <= 402.664688f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 37.965660f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 366.513657f) {
                                                if (x[0] <= 1.576473f) {
                                                    if (x[6] <= 71.001591f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 43.588869f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #26
                        if (x[6] <= 85.002834f) {
                            if (x[3] <= 382.436279f) {
                                if (x[2] <= 52.783194f) {
                                    if (x[1] <= 30.500000f) {
                                        if (x[1] <= 29.300815f) {
                                            if (x[3] <= 198.846794f) {
                                                if (x[2] <= 38.642208f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[3] <= 152.876907f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 129.487373f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    if (x[2] <= 124.920246f) {
                                        if (x[5] <= 199.710388f) {
                                            if (x[0] <= 1.903652f) {
                                                if (x[2] <= 69.369785f) {
                                                    if (x[3] <= 157.583382f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 46.934776f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 2.274378f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 232.255318f) {
                                                if (x[5] <= 306.468094f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 360.606613f) {
                                                    if (x[6] <= 44.241230f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.828632f) {
                                            if (x[4] <= 207.953911f) {
                                                if (x[2] <= 230.551445f) {
                                                    if (x[0] <= 1.491244f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 197.295578f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 352.545975f) {
                                                    if (x[5] <= 270.492996f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.172359f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 95.337002f) {
                                                if (x[6] <= 37.523256f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[0] <= 2.099165f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.969601f) {
                                                    if (x[3] <= 141.930824f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[2] <= 111.160812f) {
                                    votes[6] += 1;
                                } else {
                                    if (x[6] <= 65.629089f) {
                                        if (x[1] <= 230.848175f) {
                                            if (x[0] <= 1.461338f) {
                                                if (x[4] <= 395.854782f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 70.877033f) {
                                            if (x[4] <= 223.754028f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #27
                        if (x[6] <= 85.002834f) {
                            if (x[1] <= 30.168139f) {
                                if (x[0] <= 2.034027f) {
                                    if (x[5] <= 194.449692f) {
                                        if (x[4] <= 216.492966f) {
                                            if (x[2] <= 38.642208f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[2] <= 40.200474f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            } else {
                                if (x[5] <= 239.412727f) {
                                    if (x[0] <= 1.762453f) {
                                        if (x[4] <= 221.557655f) {
                                            if (x[5] <= 200.160309f) {
                                                if (x[1] <= 91.241608f) {
                                                    if (x[2] <= 42.794264f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 79.227173f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 209.839523f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 235.048805f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 387.264725f) {
                                                if (x[2] <= 214.898499f) {
                                                    if (x[3] <= 107.586159f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 394.903778f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 446.012604f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 77.018826f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[3] <= 62.096022f) {
                                                if (x[1] <= 89.713818f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 100.484653f) {
                                                    if (x[0] <= 1.963296f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 88.047112f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 609.889862f) {
                                        if (x[0] <= 1.258209f) {
                                            if (x[1] <= 87.641071f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[0] <= 1.173262f) {
                                                    if (x[3] <= 261.145721f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 38.696585f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 379.900665f) {
                                                if (x[4] <= 434.034882f) {
                                                    if (x[2] <= 144.240990f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 448.386993f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 361.923325f) {
                                            if (x[0] <= 1.203613f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[0] <= 1.266761f) {
                                                    if (x[2] <= 263.050247f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 724.699890f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #28
                        if (x[6] <= 85.002834f) {
                            if (x[0] <= 1.892655f) {
                                if (x[2] <= 52.060467f) {
                                    if (x[4] <= 232.110489f) {
                                        if (x[2] <= 38.638073f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[1] <= 30.500000f) {
                                                if (x[6] <= 42.674467f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[0] <= 1.468528f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 33.136835f) {
                                                    votes[4] += 1;
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        votes[5] += 1;
                                    }
                                } else {
                                    if (x[5] <= 317.635422f) {
                                        if (x[3] <= 202.203461f) {
                                            if (x[4] <= 220.498116f) {
                                                if (x[0] <= 1.626364f) {
                                                    if (x[1] <= 201.492401f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 80.761169f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 137.592743f) {
                                                    if (x[4] <= 267.887131f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.601439f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 387.264725f) {
                                                if (x[5] <= 162.746429f) {
                                                    if (x[2] <= 213.118347f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 130.189728f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 434.599792f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 620.944244f) {
                                            if (x[3] <= 333.955292f) {
                                                if (x[5] <= 404.777161f) {
                                                    if (x[2] <= 222.173294f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 32.351870f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 379.733215f) {
                                                    if (x[1] <= 182.042061f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 332.833038f) {
                                                if (x[6] <= 69.893070f) {
                                                    if (x[0] <= 1.408901f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 53.365204f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[1] <= 25.208606f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[0] <= 1.983836f) {
                                        if (x[4] <= 163.098747f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #29
                        if (x[2] <= 52.758541f) {
                            if (x[3] <= 199.952072f) {
                                if (x[0] <= 1.507787f) {
                                    if (x[3] <= 104.149231f) {
                                        if (x[6] <= 86.022453f) {
                                            if (x[6] <= 54.284529f) {
                                                if (x[0] <= 1.359097f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[3] <= 80.132557f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 35.949867f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 84.919567f) {
                                            if (x[1] <= 30.500000f) {
                                                if (x[2] <= 38.574921f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    if (x[2] <= 46.105911f) {
                                        if (x[6] <= 85.792114f) {
                                            if (x[0] <= 1.910198f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[2] <= 47.489298f) {
                                            votes[2] += 1;
                                        } else {
                                            if (x[0] <= 1.694132f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[6] <= 84.821243f) {
                                if (x[4] <= 216.252975f) {
                                    if (x[6] <= 79.808861f) {
                                        if (x[2] <= 124.825245f) {
                                            if (x[1] <= 30.814351f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[2] <= 91.798683f) {
                                                    if (x[4] <= 207.995186f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 109.437756f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.838300f) {
                                                if (x[3] <= 332.284210f) {
                                                    if (x[5] <= 306.785309f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 573.912445f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 92.403702f) {
                                                    if (x[0] <= 2.002100f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 72.688957f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 115.876392f) {
                                            votes[4] += 1;
                                        } else {
                                            votes[4] += 1;
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.740445f) {
                                        if (x[1] <= 122.703205f) {
                                            if (x[5] <= 370.150085f) {
                                                if (x[1] <= 93.880154f) {
                                                    if (x[6] <= 36.766180f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 69.070644f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 554.935150f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 384.358704f) {
                                                if (x[0] <= 1.213376f) {
                                                    if (x[5] <= 262.210495f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 331.169220f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 69.227558f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 145.173256f) {
                                            if (x[0] <= 2.121939f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #30
                        if (x[6] <= 84.980587f) {
                            if (x[2] <= 52.528431f) {
                                if (x[4] <= 218.592033f) {
                                    if (x[2] <= 41.131647f) {
                                        if (x[6] <= 31.973986f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[1] <= 28.500000f) {
                                                if (x[0] <= 1.743439f) {
                                                    votes[0] += 1;
                                                } else {
                                                    if (x[2] <= 35.778934f) {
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
                                        if (x[1] <= 30.500000f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[5] <= 129.487373f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[4] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                if (x[1] <= 123.010303f) {
                                    if (x[4] <= 227.120224f) {
                                        if (x[0] <= 1.871478f) {
                                            if (x[5] <= 200.160309f) {
                                                if (x[3] <= 200.802925f) {
                                                    if (x[4] <= 70.694443f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 69.962635f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 388.620285f) {
                                                    if (x[5] <= 225.275124f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.408091f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 160.204506f) {
                                                if (x[0] <= 1.975258f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 362.693970f) {
                                            if (x[1] <= 71.147251f) {
                                                if (x[0] <= 1.681065f) {
                                                    if (x[6] <= 51.417952f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 276.122345f) {
                                                    if (x[4] <= 261.080109f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 428.227295f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.296706f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 250.908882f) {
                                        if (x[3] <= 369.717987f) {
                                            if (x[5] <= 258.373596f) {
                                                if (x[5] <= 200.761116f) {
                                                    if (x[2] <= 341.951004f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 226.725990f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 232.404076f) {
                                                    if (x[5] <= 421.256989f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 533.696259f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 553.042542f) {
                                                if (x[0] <= 1.156564f) {
                                                    if (x[2] <= 281.099182f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.236170f) {
                                            if (x[1] <= 177.024689f) {
                                                if (x[2] <= 188.339867f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.172359f) {
                                                    if (x[3] <= 231.706902f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 36.802462f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 431.696274f) {
                                                if (x[3] <= 404.895752f) {
                                                    if (x[6] <= 64.042147f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 401.468063f) {
                                                    if (x[3] <= 166.182487f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        int maxIdx = 0;
                        for (int i = 1; i < 7; i++) {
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
                            case 4: return "regional_haze";
                            case 5: return "vehicle_combustion";
                            case 6: return "waste_burning";
                            default: return "unknown";
                        }
                    }
            };
        }
    }
}
