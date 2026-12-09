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
                            if (x[2] <= 31.041313f) {
                                votes[0] += 1;
                            } else {
                                if (x[5] <= 267.109451f) {
                                    if (x[2] <= 157.952362f) {
                                        if (x[4] <= 223.639984f) {
                                            if (x[0] <= 1.975258f) {
                                                if (x[3] <= 200.876801f) {
                                                    if (x[5] <= 199.539673f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 118.076351f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.607779f) {
                                                if (x[0] <= 1.178424f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 169.277924f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 270.860886f) {
                                            if (x[6] <= 79.803085f) {
                                                if (x[3] <= 255.490234f) {
                                                    if (x[4] <= 217.107635f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 209.373466f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[4] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 214.800354f) {
                                                if (x[1] <= 132.949440f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 325.681458f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 327.089172f) {
                                                    if (x[1] <= 271.631439f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 401.478638f) {
                                        if (x[1] <= 91.431744f) {
                                            if (x[3] <= 230.797943f) {
                                                if (x[2] <= 99.457745f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 93.146122f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 188.425888f) {
                                                if (x[2] <= 200.767738f) {
                                                    if (x[3] <= 363.255264f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.381058f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 320.355484f) {
                                                    if (x[0] <= 1.346207f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 41.810057f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 357.190155f) {
                                            if (x[5] <= 358.700821f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 452.611740f) {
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
                        // tree #2
                        if (x[1] <= 15.500000f) {
                            if (x[6] <= 85.391960f) {
                                if (x[5] <= 195.332802f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[5] <= 239.719147f) {
                                if (x[0] <= 1.857948f) {
                                    if (x[6] <= 84.999256f) {
                                        if (x[2] <= 121.839550f) {
                                            if (x[4] <= 219.283356f) {
                                                if (x[5] <= 200.775681f) {
                                                    if (x[0] <= 1.376407f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 349.402573f) {
                                                    if (x[2] <= 101.523552f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.433537f) {
                                                if (x[3] <= 365.430298f) {
                                                    if (x[4] <= 220.893967f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.257952f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.696057f) {
                                                    if (x[5] <= 195.616241f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.753339f) {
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
                                } else {
                                    if (x[0] <= 1.980215f) {
                                        if (x[6] <= 74.410915f) {
                                            if (x[2] <= 179.610855f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[0] <= 1.292174f) {
                                    if (x[0] <= 1.171999f) {
                                        if (x[5] <= 365.712936f) {
                                            if (x[2] <= 249.435257f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 261.145721f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[2] <= 196.797836f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 105.489231f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[3] <= 297.621338f) {
                                                if (x[5] <= 439.434616f) {
                                                    if (x[4] <= 228.876923f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 164.931946f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.231190f) {
                                                    if (x[5] <= 297.838211f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 196.397743f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.525788f) {
                                        if (x[2] <= 171.708801f) {
                                            if (x[0] <= 1.328983f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[3] <= 314.546371f) {
                                                    if (x[0] <= 1.411268f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 608.911469f) {
                                                if (x[5] <= 321.165085f) {
                                                    if (x[4] <= 342.969147f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 33.406324f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 300.579498f) {
                                                    if (x[0] <= 1.484118f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 336.439575f) {
                                            if (x[1] <= 158.214310f) {
                                                if (x[6] <= 51.535828f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[4] <= 132.828346f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 236.523590f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[6] <= 57.485476f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                }
                            }
                        }
                        // tree #3
                        if (x[2] <= 27.831264f) {
                            if (x[4] <= 218.209106f) {
                                if (x[2] <= 22.166041f) {
                                    if (x[3] <= 126.046829f) {
                                        if (x[1] <= 10.500000f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[5] <= 83.089504f) {
                                                if (x[3] <= 94.902756f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 12.500000f) {
                                                    if (x[3] <= 72.418430f) {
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
                                        if (x[6] <= 85.204765f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    if (x[1] <= 15.500000f) {
                                        if (x[6] <= 78.173454f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[0] <= 1.863001f) {
                                if (x[3] <= 379.987930f) {
                                    if (x[6] <= 84.980587f) {
                                        if (x[5] <= 353.388092f) {
                                            if (x[3] <= 197.587128f) {
                                                if (x[1] <= 139.029625f) {
                                                    if (x[5] <= 200.162819f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 220.223297f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 238.404610f) {
                                                    if (x[5] <= 70.180374f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 170.036972f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.185169f) {
                                                if (x[4] <= 263.132507f) {
                                                    if (x[4] <= 199.830849f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 199.582756f) {
                                                    if (x[2] <= 133.494789f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 541.455872f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[3] <= 424.543625f) {
                                        if (x[2] <= 219.688850f) {
                                            votes[6] += 1;
                                        } else {
                                            if (x[1] <= 267.161392f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 437.424057f) {
                                            votes[6] += 1;
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.952283f) {
                                    if (x[6] <= 77.626446f) {
                                        if (x[5] <= 93.275436f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[6] <= 74.314266f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            }
                        }
                        // tree #4
                        if (x[6] <= 84.984165f) {
                            if (x[3] <= 379.987930f) {
                                if (x[1] <= 15.558331f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[5] <= 258.135132f) {
                                        if (x[0] <= 1.787413f) {
                                            if (x[0] <= 1.554849f) {
                                                if (x[4] <= 222.059982f) {
                                                    if (x[5] <= 200.162819f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.155194f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 205.708298f) {
                                                    if (x[4] <= 220.523628f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 64.219589f) {
                                                if (x[5] <= 94.970654f) {
                                                    if (x[1] <= 54.307724f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 86.187447f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.857660f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 481.988388f) {
                                            if (x[1] <= 126.348114f) {
                                                if (x[1] <= 72.053291f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[0] <= 1.463178f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 452.177826f) {
                                                    if (x[3] <= 168.001945f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.333619f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 451.774567f) {
                                                if (x[4] <= 308.019394f) {
                                                    if (x[3] <= 250.408569f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 213.351166f) {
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
                            } else {
                                if (x[3] <= 412.601715f) {
                                    if (x[1] <= 158.195908f) {
                                        votes[5] += 1;
                                    } else {
                                        votes[6] += 1;
                                    }
                                } else {
                                    if (x[1] <= 117.536629f) {
                                        if (x[1] <= 89.468922f) {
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
                            votes[2] += 1;
                        }
                        // tree #5
                        if (x[6] <= 84.984165f) {
                            if (x[1] <= 15.063007f) {
                                votes[0] += 1;
                            } else {
                                if (x[1] <= 133.918243f) {
                                    if (x[4] <= 225.763329f) {
                                        if (x[3] <= 200.663742f) {
                                            if (x[0] <= 1.838300f) {
                                                if (x[2] <= 132.853310f) {
                                                    if (x[5] <= 199.687904f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.626364f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 56.038368f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[0] <= 1.984935f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.595969f) {
                                                if (x[1] <= 90.478340f) {
                                                    if (x[5] <= 231.622894f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 132.971931f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 91.088200f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 213.870506f) {
                                            if (x[0] <= 1.721753f) {
                                                if (x[4] <= 349.637283f) {
                                                    if (x[6] <= 36.877428f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.224191f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 309.001587f) {
                                        if (x[0] <= 1.640632f) {
                                            if (x[0] <= 1.152953f) {
                                                if (x[3] <= 233.194725f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[1] <= 210.251396f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 299.850693f) {
                                                    if (x[4] <= 219.026711f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 270.321335f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.756877f) {
                                                if (x[5] <= 120.887665f) {
                                                    if (x[0] <= 1.681608f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.995145f) {
                                                    if (x[0] <= 1.900371f) {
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
                                        if (x[4] <= 356.247238f) {
                                            if (x[5] <= 620.944244f) {
                                                if (x[0] <= 1.326688f) {
                                                    if (x[2] <= 200.228477f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 402.319672f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 758.892883f) {
                                                    if (x[3] <= 272.828461f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 599.468964f) {
                                                if (x[2] <= 355.603577f) {
                                                    if (x[6] <= 48.355600f) {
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
                                    }
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #6
                        if (x[2] <= 27.892371f) {
                            if (x[2] <= 23.856419f) {
                                if (x[1] <= 10.500000f) {
                                    if (x[0] <= 1.327435f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    if (x[6] <= 85.137806f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            } else {
                                if (x[6] <= 85.964184f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[5] <= 239.896927f) {
                                if (x[6] <= 84.980587f) {
                                    if (x[3] <= 247.890991f) {
                                        if (x[2] <= 219.883873f) {
                                            if (x[0] <= 1.877227f) {
                                                if (x[5] <= 200.160309f) {
                                                    if (x[4] <= 220.187241f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.485789f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.984935f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.640632f) {
                                                if (x[4] <= 220.223297f) {
                                                    if (x[0] <= 1.390006f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 288.703506f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 132.474983f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[2] <= 393.759445f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 394.709244f) {
                                            if (x[1] <= 269.067108f) {
                                                if (x[2] <= 153.875084f) {
                                                    if (x[3] <= 341.157242f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 260.242249f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 413.188095f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 429.431381f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[1] <= 122.703205f) {
                                    if (x[1] <= 61.490583f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[3] <= 392.096451f) {
                                            if (x[5] <= 370.150085f) {
                                                if (x[1] <= 96.505451f) {
                                                    if (x[5] <= 278.653931f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 167.654198f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 81.615662f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[5] <= 597.477051f) {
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
                                } else {
                                    if (x[0] <= 1.448249f) {
                                        if (x[2] <= 441.509079f) {
                                            if (x[3] <= 355.240967f) {
                                                if (x[3] <= 195.599861f) {
                                                    if (x[4] <= 392.937393f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 40.948009f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 640.194183f) {
                                                    if (x[3] <= 390.692413f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 536.899750f) {
                                                if (x[5] <= 383.089798f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 158.214310f) {
                                            if (x[1] <= 142.649864f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 72.302998f) {
                                                if (x[5] <= 319.524216f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[1] <= 284.467941f) {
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
                            }
                        }
                        // tree #7
                        if (x[1] <= 15.063007f) {
                            if (x[6] <= 85.201633f) {
                                if (x[5] <= 192.001526f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[0] <= 1.888841f) {
                                if (x[1] <= 122.199551f) {
                                    if (x[2] <= 51.823866f) {
                                        if (x[6] <= 80.997047f) {
                                            if (x[3] <= 162.354836f) {
                                                votes[4] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[1] <= 72.113590f) {
                                            if (x[0] <= 1.276043f) {
                                                if (x[3] <= 202.534622f) {
                                                    if (x[2] <= 68.229282f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 85.174038f) {
                                                    if (x[3] <= 217.936562f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 201.071075f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 85.309353f) {
                                                if (x[5] <= 329.939423f) {
                                                    if (x[2] <= 147.243286f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 41.814833f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 321.917480f) {
                                        if (x[6] <= 74.939236f) {
                                            if (x[0] <= 1.152953f) {
                                                if (x[3] <= 174.453598f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[6] <= 52.799072f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 190.095055f) {
                                                    if (x[4] <= 209.935463f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.483431f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 182.911736f) {
                                                if (x[5] <= 171.828613f) {
                                                    if (x[2] <= 215.843872f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 172.896408f) {
                                            if (x[0] <= 1.247284f) {
                                                if (x[0] <= 1.175226f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[5] <= 285.840302f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 150.326721f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 54.455736f) {
                                                if (x[0] <= 1.409316f) {
                                                    if (x[5] <= 551.218231f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 300.093643f) {
                                                    if (x[2] <= 286.569443f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 282.701599f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.980215f) {
                                    if (x[2] <= 165.587936f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        }
                        // tree #8
                        if (x[0] <= 1.890895f) {
                            if (x[6] <= 84.984165f) {
                                if (x[3] <= 380.935883f) {
                                    if (x[1] <= 20.174488f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[3] <= 190.669067f) {
                                            if (x[1] <= 111.082390f) {
                                                if (x[4] <= 220.308525f) {
                                                    if (x[1] <= 72.227760f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 303.117767f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 352.879578f) {
                                                    if (x[4] <= 220.223297f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.341691f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 154.741829f) {
                                                if (x[5] <= 370.847260f) {
                                                    if (x[4] <= 107.962292f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 290.779434f) {
                                                    if (x[5] <= 398.897278f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 180.574310f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 72.312313f) {
                                        votes[6] += 1;
                                    } else {
                                        if (x[5] <= 257.751640f) {
                                            if (x[6] <= 69.293079f) {
                                                if (x[5] <= 216.037857f) {
                                                    if (x[3] <= 446.968048f) {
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
                                            if (x[5] <= 634.426910f) {
                                                votes[6] += 1;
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
                            if (x[2] <= 39.856758f) {
                                votes[0] += 1;
                            } else {
                                if (x[2] <= 177.349350f) {
                                    if (x[1] <= 69.417442f) {
                                        if (x[2] <= 83.170834f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[1] <= 61.916553f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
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
                        if (x[1] <= 15.063007f) {
                            if (x[2] <= 18.042807f) {
                                if (x[1] <= 11.500000f) {
                                    if (x[6] <= 82.901611f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    if (x[3] <= 132.403389f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                }
                            } else {
                                if (x[5] <= 81.182709f) {
                                    if (x[0] <= 1.457944f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    if (x[2] <= 18.902808f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[3] <= 107.296024f) {
                                            if (x[2] <= 20.379135f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[2] <= 22.412125f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 74.882969f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[0] <= 1.838300f) {
                                if (x[6] <= 84.980587f) {
                                    if (x[3] <= 380.352097f) {
                                        if (x[3] <= 199.967918f) {
                                            if (x[0] <= 1.600930f) {
                                                if (x[2] <= 145.702827f) {
                                                    if (x[0] <= 1.324985f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 320.975220f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 252.749161f) {
                                                    if (x[2] <= 216.408318f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 120.538013f) {
                                                if (x[0] <= 1.666679f) {
                                                    if (x[2] <= 103.464081f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 326.888474f) {
                                                    if (x[6] <= 68.578766f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 185.625092f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 112.168404f) {
                                            if (x[1] <= 72.312313f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.495092f) {
                                                if (x[3] <= 405.397034f) {
                                                    if (x[4] <= 282.293228f) {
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
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[4] <= 57.179731f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[1] <= 59.016567f) {
                                        if (x[6] <= 78.936962f) {
                                            if (x[5] <= 77.589466f) {
                                                if (x[5] <= 52.578165f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 158.671013f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[6] <= 63.067392f) {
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
                                        if (x[5] <= 228.019493f) {
                                            if (x[0] <= 1.935227f) {
                                                if (x[1] <= 147.766258f) {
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
                        // tree #10
                        if (x[3] <= 380.484451f) {
                            if (x[4] <= 234.277786f) {
                                if (x[0] <= 1.890895f) {
                                    if (x[2] <= 27.752503f) {
                                        if (x[2] <= 22.228021f) {
                                            if (x[4] <= 217.045525f) {
                                                if (x[1] <= 10.500000f) {
                                                    if (x[6] <= 81.302685f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 79.066795f) {
                                                        votes[0] += 1;
                                                    } else {
                                                        votes[0] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            if (x[6] <= 85.924503f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[2] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 84.980587f) {
                                            if (x[5] <= 204.269585f) {
                                                if (x[0] <= 1.567651f) {
                                                    if (x[6] <= 78.567516f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 79.390366f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 119.581989f) {
                                                    if (x[0] <= 1.596397f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 195.610664f) {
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
                                    if (x[0] <= 1.975258f) {
                                        if (x[2] <= 114.258057f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[0] <= 1.923607f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[1] <= 126.326435f) {
                                    if (x[6] <= 79.711597f) {
                                        if (x[5] <= 362.693970f) {
                                            if (x[0] <= 1.903840f) {
                                                if (x[3] <= 309.200638f) {
                                                    if (x[1] <= 111.795757f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[1] <= 95.387741f) {
                                                votes[3] += 1;
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[2] <= 513.828888f) {
                                        if (x[4] <= 431.579544f) {
                                            if (x[0] <= 1.160354f) {
                                                if (x[0] <= 1.113290f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 64.046495f) {
                                                    if (x[6] <= 31.888644f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 254.282585f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 240.954071f) {
                                                if (x[3] <= 192.243195f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[5] += 1;
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[4] <= 455.988968f) {
                                if (x[1] <= 82.446819f) {
                                    votes[6] += 1;
                                } else {
                                    if (x[5] <= 258.441063f) {
                                        if (x[1] <= 155.914062f) {
                                            if (x[0] <= 1.316298f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 425.188583f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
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
                        if (x[1] <= 15.063007f) {
                            if (x[5] <= 197.716103f) {
                                if (x[6] <= 85.201633f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[0] += 1;
                            }
                        } else {
                            if (x[6] <= 84.879871f) {
                                if (x[2] <= 176.210747f) {
                                    if (x[5] <= 199.959854f) {
                                        if (x[0] <= 1.945260f) {
                                            if (x[1] <= 54.044956f) {
                                                if (x[1] <= 35.780125f) {
                                                    votes[4] += 1;
                                                } else {
                                                    if (x[5] <= 38.117844f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.554750f) {
                                                    if (x[3] <= 193.548676f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 219.605789f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 2.135246f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 131.275261f) {
                                            if (x[5] <= 385.990631f) {
                                                if (x[5] <= 231.123688f) {
                                                    if (x[1] <= 70.164467f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 319.594421f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 367.769318f) {
                                                    if (x[2] <= 145.825333f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.773331f) {
                                        if (x[6] <= 74.939236f) {
                                            if (x[3] <= 326.888474f) {
                                                if (x[0] <= 1.220726f) {
                                                    if (x[4] <= 202.644890f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 303.323151f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 442.211914f) {
                                                    if (x[5] <= 197.816376f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.563242f) {
                                                if (x[3] <= 184.521721f) {
                                                    if (x[4] <= 128.684269f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 261.151489f) {
                                            if (x[0] <= 1.818097f) {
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
                        // tree #12
                        if (x[2] <= 27.752503f) {
                            if (x[0] <= 1.498633f) {
                                if (x[6] <= 85.034359f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 85.900356f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[3] <= 377.954926f) {
                                if (x[0] <= 1.888841f) {
                                    if (x[1] <= 120.073307f) {
                                        if (x[3] <= 222.783257f) {
                                            if (x[6] <= 84.839912f) {
                                                if (x[1] <= 80.101295f) {
                                                    if (x[5] <= 200.775681f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 221.507118f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 361.965744f) {
                                                if (x[3] <= 235.333504f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[0] <= 1.563123f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[4] <= 220.311066f) {
                                            if (x[4] <= 63.468552f) {
                                                if (x[0] <= 1.617511f) {
                                                    if (x[1] <= 180.609337f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 199.330383f) {
                                                    if (x[0] <= 1.565341f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 324.007339f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 320.878204f) {
                                                if (x[0] <= 1.158812f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[4] <= 385.513733f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.172359f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[0] <= 1.357610f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.983836f) {
                                        if (x[3] <= 193.383034f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                }
                            } else {
                                if (x[4] <= 455.988968f) {
                                    if (x[6] <= 72.468552f) {
                                        if (x[2] <= 111.744549f) {
                                            votes[6] += 1;
                                        } else {
                                            if (x[3] <= 402.319672f) {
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
                        }
                        // tree #13
                        if (x[6] <= 84.984165f) {
                            if (x[1] <= 15.063007f) {
                                if (x[2] <= 26.029207f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                if (x[0] <= 1.838162f) {
                                    if (x[5] <= 320.878204f) {
                                        if (x[4] <= 221.346222f) {
                                            if (x[4] <= 68.521751f) {
                                                if (x[2] <= 220.026627f) {
                                                    if (x[0] <= 1.303272f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.324857f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 215.423775f) {
                                                    if (x[3] <= 200.876801f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 358.862381f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 407.184143f) {
                                                if (x[1] <= 137.382851f) {
                                                    if (x[0] <= 1.497340f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 371.729599f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 226.361305f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[1] <= 255.267654f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 643.587219f) {
                                            if (x[3] <= 331.616547f) {
                                                if (x[3] <= 199.619576f) {
                                                    if (x[1] <= 88.013618f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 392.700500f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 173.762398f) {
                                                    if (x[1] <= 126.606266f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 148.116119f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 762.086792f) {
                                                if (x[3] <= 361.000397f) {
                                                    if (x[0] <= 1.264218f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.986370f) {
                                        if (x[1] <= 59.297861f) {
                                            votes[4] += 1;
                                        } else {
                                            if (x[3] <= 189.363884f) {
                                                if (x[1] <= 186.341576f) {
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
                            votes[2] += 1;
                        }
                        // tree #14
                        if (x[0] <= 1.953619f) {
                            if (x[6] <= 84.984165f) {
                                if (x[3] <= 370.280167f) {
                                    if (x[4] <= 220.442863f) {
                                        if (x[1] <= 18.564325f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[4] <= 63.427000f) {
                                                if (x[1] <= 167.468658f) {
                                                    if (x[1] <= 95.987072f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            } else {
                                                if (x[1] <= 135.044853f) {
                                                    if (x[3] <= 200.802925f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 261.721878f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.153587f) {
                                            if (x[5] <= 365.899170f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 361.107971f) {
                                                if (x[2] <= 148.445900f) {
                                                    if (x[3] <= 187.006027f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 63.344889f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 574.354645f) {
                                                    if (x[3] <= 313.736023f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 233.996849f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 418.512390f) {
                                        if (x[1] <= 175.399551f) {
                                            votes[6] += 1;
                                        } else {
                                            if (x[5] <= 194.951447f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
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
                                votes[2] += 1;
                            }
                        } else {
                            if (x[6] <= 33.091616f) {
                                votes[1] += 1;
                            } else {
                                if (x[0] <= 2.007197f) {
                                    votes[1] += 1;
                                } else {
                                    votes[1] += 1;
                                }
                            }
                        }
                        // tree #15
                        if (x[1] <= 15.063007f) {
                            if (x[2] <= 25.895234f) {
                                if (x[6] <= 85.201633f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[0] += 1;
                            }
                        } else {
                            if (x[6] <= 84.980587f) {
                                if (x[5] <= 267.589127f) {
                                    if (x[3] <= 200.289787f) {
                                        if (x[0] <= 1.892213f) {
                                            if (x[1] <= 81.009254f) {
                                                if (x[5] <= 200.775681f) {
                                                    if (x[4] <= 225.003960f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 79.998665f) {
                                                    if (x[5] <= 199.837990f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.975258f) {
                                                if (x[6] <= 50.072559f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.718131f) {
                                            if (x[0] <= 1.215429f) {
                                                if (x[1] <= 97.034054f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[0] <= 1.196259f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 146.861107f) {
                                                    if (x[4] <= 122.534798f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 70.976959f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 237.430946f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 400.643692f) {
                                        if (x[5] <= 659.919128f) {
                                            if (x[0] <= 1.282136f) {
                                                if (x[3] <= 344.953247f) {
                                                    if (x[1] <= 265.933777f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 387.615540f) {
                                                    if (x[2] <= 108.741989f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 296.597733f) {
                                                if (x[3] <= 309.659531f) {
                                                    if (x[6] <= 69.350937f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 185.920715f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[4] <= 427.406052f) {
                                                votes[6] += 1;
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
                        // tree #16
                        if (x[1] <= 15.063007f) {
                            if (x[5] <= 51.218128f) {
                                if (x[0] <= 1.543580f) {
                                    if (x[6] <= 82.437241f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                if (x[0] <= 1.260131f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[6] <= 85.204765f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            }
                        } else {
                            if (x[6] <= 84.999367f) {
                                if (x[4] <= 220.478127f) {
                                    if (x[5] <= 200.807556f) {
                                        if (x[6] <= 79.801300f) {
                                            if (x[5] <= 165.213158f) {
                                                if (x[1] <= 62.200386f) {
                                                    if (x[2] <= 93.162849f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.765160f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 116.072552f) {
                                                    if (x[0] <= 1.759642f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 222.813766f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 75.172146f) {
                                            if (x[1] <= 117.602459f) {
                                                if (x[5] <= 256.891640f) {
                                                    if (x[0] <= 1.690679f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 392.906342f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 610.185974f) {
                                                    if (x[3] <= 332.189102f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 670.248993f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 380.970901f) {
                                        if (x[1] <= 133.010094f) {
                                            if (x[5] <= 362.693970f) {
                                                if (x[3] <= 140.178398f) {
                                                    if (x[4] <= 271.704254f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.732318f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 145.601326f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.172359f) {
                                                if (x[5] <= 266.715454f) {
                                                    if (x[5] <= 121.695320f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.781085f) {
                                                    if (x[6] <= 74.386101f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 201.888023f) {
                                            if (x[1] <= 141.238686f) {
                                                if (x[5] <= 296.767441f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 318.562363f) {
                                                if (x[5] <= 166.068565f) {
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
                        }
                        // tree #17
                        if (x[2] <= 27.798612f) {
                            if (x[6] <= 85.268593f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[0] <= 1.838162f) {
                                if (x[2] <= 150.277489f) {
                                    if (x[2] <= 51.541496f) {
                                        if (x[5] <= 207.327950f) {
                                            if (x[3] <= 57.103083f) {
                                                votes[2] += 1;
                                            } else {
                                                if (x[1] <= 34.089577f) {
                                                    if (x[4] <= 190.735939f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 138.201851f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[5] += 1;
                                        }
                                    } else {
                                        if (x[6] <= 84.957935f) {
                                            if (x[3] <= 187.448830f) {
                                                if (x[1] <= 80.101295f) {
                                                    if (x[5] <= 200.526215f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 200.160309f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.210319f) {
                                                    if (x[6] <= 60.406328f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 63.308464f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    if (x[5] <= 317.686752f) {
                                        if (x[4] <= 216.861443f) {
                                            if (x[0] <= 1.349865f) {
                                                if (x[5] <= 195.958160f) {
                                                    if (x[0] <= 1.152723f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 234.776649f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.564668f) {
                                                    if (x[6] <= 83.588402f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 116.776119f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 495.146347f) {
                                                if (x[1] <= 177.613579f) {
                                                    if (x[3] <= 425.879700f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 51.631308f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 258.282043f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 222.822227f) {
                                            if (x[2] <= 264.010925f) {
                                                if (x[5] <= 622.036041f) {
                                                    if (x[5] <= 353.400650f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.261296f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 353.364838f) {
                                                    if (x[3] <= 186.555206f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 353.256302f) {
                                                if (x[0] <= 1.395787f) {
                                                    if (x[1] <= 267.420151f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 396.113892f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 510.988907f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[6] <= 81.991631f) {
                                    if (x[0] <= 1.927570f) {
                                        if (x[2] <= 180.807983f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        }
                        // tree #18
                        if (x[1] <= 15.063007f) {
                            if (x[4] <= 217.045525f) {
                                if (x[2] <= 18.042807f) {
                                    if (x[6] <= 83.416210f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    if (x[0] <= 1.554427f) {
                                        if (x[6] <= 85.034359f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    } else {
                                        if (x[2] <= 25.924368f) {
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
                            if (x[5] <= 261.089172f) {
                                if (x[6] <= 85.051071f) {
                                    if (x[3] <= 231.216751f) {
                                        if (x[3] <= 200.059082f) {
                                            if (x[5] <= 199.962555f) {
                                                if (x[1] <= 32.847767f) {
                                                    if (x[6] <= 44.926075f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 151.492889f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 267.928345f) {
                                                    if (x[2] <= 324.123657f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 149.719963f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 264.703857f) {
                                                if (x[1] <= 92.917461f) {
                                                    if (x[1] <= 61.028502f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 187.699059f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 194.365555f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 158.502190f) {
                                            if (x[1] <= 102.040543f) {
                                                if (x[5] <= 69.121065f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[2] <= 126.800510f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 114.606544f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[1] <= 129.298512f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 361.750397f) {
                                                if (x[1] <= 286.880859f) {
                                                    if (x[3] <= 375.935928f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 52.396130f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 417.759903f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[2] <= 292.423370f) {
                                                        votes[5] += 1;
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
                                if (x[3] <= 379.733215f) {
                                    if (x[1] <= 87.373554f) {
                                        if (x[3] <= 205.326096f) {
                                            if (x[5] <= 318.902328f) {
                                                votes[5] += 1;
                                            } else {
                                                votes[5] += 1;
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 320.975220f) {
                                            if (x[0] <= 1.243567f) {
                                                votes[3] += 1;
                                            } else {
                                                if (x[4] <= 383.735947f) {
                                                    if (x[0] <= 1.366597f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.201809f) {
                                                if (x[3] <= 169.742882f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[0] <= 1.179900f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 310.830032f) {
                                                    if (x[2] <= 414.273956f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 542.286743f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[3] <= 399.267593f) {
                                        votes[6] += 1;
                                    } else {
                                        votes[6] += 1;
                                    }
                                }
                            }
                        }
                        // tree #19
                        if (x[2] <= 27.877372f) {
                            if (x[6] <= 85.169689f) {
                                votes[0] += 1;
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[6] <= 84.980587f) {
                                if (x[3] <= 379.733215f) {
                                    if (x[0] <= 1.888841f) {
                                        if (x[5] <= 320.878204f) {
                                            if (x[4] <= 221.226364f) {
                                                if (x[3] <= 199.976021f) {
                                                    if (x[6] <= 78.588833f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 149.768593f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 130.906578f) {
                                                    if (x[1] <= 96.052773f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 429.240341f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 409.813904f) {
                                                if (x[2] <= 467.859299f) {
                                                    if (x[0] <= 1.184377f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 402.027771f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.986370f) {
                                            if (x[0] <= 1.923607f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            votes[1] += 1;
                                        }
                                    }
                                } else {
                                    if (x[3] <= 416.110397f) {
                                        if (x[1] <= 173.203026f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[0] <= 1.242042f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[2] <= 89.825264f) {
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
                        // tree #20
                        if (x[1] <= 15.063007f) {
                            if (x[0] <= 1.486147f) {
                                if (x[6] <= 84.852608f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                if (x[6] <= 83.416210f) {
                                    if (x[0] <= 1.906033f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[0] += 1;
                                    }
                                } else {
                                    votes[0] += 1;
                                }
                            }
                        } else {
                            if (x[6] <= 84.999256f) {
                                if (x[0] <= 1.800092f) {
                                    if (x[1] <= 133.035721f) {
                                        if (x[3] <= 200.268143f) {
                                            if (x[1] <= 62.171732f) {
                                                if (x[5] <= 203.022827f) {
                                                    if (x[1] <= 51.160168f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 80.017040f) {
                                                    if (x[0] <= 1.544911f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.155194f) {
                                                if (x[5] <= 280.350143f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 129.362434f) {
                                                    if (x[3] <= 286.648071f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 384.134109f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 74.386101f) {
                                            if (x[5] <= 306.192169f) {
                                                if (x[3] <= 382.680176f) {
                                                    if (x[0] <= 1.589376f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 69.227558f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 321.495850f) {
                                                    if (x[0] <= 1.172359f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 702.538483f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 122.029060f) {
                                                votes[4] += 1;
                                            } else {
                                                if (x[0] <= 1.563242f) {
                                                    if (x[3] <= 123.457581f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[4] += 1;
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 239.359985f) {
                                        if (x[4] <= 54.987698f) {
                                            votes[1] += 1;
                                        } else {
                                            if (x[6] <= 33.547316f) {
                                                if (x[1] <= 92.268169f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.876992f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[3] <= 120.926331f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        votes[3] += 1;
                                    }
                                }
                            } else {
                                votes[2] += 1;
                            }
                        }
                        // tree #21
                        if (x[3] <= 387.349976f) {
                            if (x[6] <= 85.002834f) {
                                if (x[5] <= 319.865616f) {
                                    if (x[1] <= 15.558331f) {
                                        if (x[6] <= 39.234135f) {
                                            if (x[1] <= 12.482193f) {
                                                votes[0] += 1;
                                            } else {
                                                if (x[2] <= 21.229440f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.755201f) {
                                            if (x[4] <= 219.293900f) {
                                                if (x[3] <= 199.976021f) {
                                                    if (x[0] <= 1.552922f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 239.869087f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.154156f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[4] <= 368.989243f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.877227f) {
                                                if (x[4] <= 168.307480f) {
                                                    if (x[1] <= 75.203083f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            } else {
                                                if (x[2] <= 123.201710f) {
                                                    if (x[0] <= 2.029892f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 35.561195f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[2] <= 105.443954f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[5] <= 556.423767f) {
                                            if (x[4] <= 383.822189f) {
                                                if (x[6] <= 49.450157f) {
                                                    if (x[0] <= 1.525379f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 284.918777f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 750.146057f) {
                                                if (x[3] <= 250.076584f) {
                                                    if (x[1] <= 165.696320f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 265.567978f) {
                                                        votes[3] += 1;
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
                            } else {
                                votes[2] += 1;
                            }
                        } else {
                            if (x[3] <= 418.438843f) {
                                if (x[3] <= 401.043121f) {
                                    votes[6] += 1;
                                } else {
                                    votes[5] += 1;
                                }
                            } else {
                                votes[6] += 1;
                            }
                        }
                        // tree #22
                        if (x[2] <= 27.798612f) {
                            if (x[4] <= 217.684853f) {
                                if (x[1] <= 15.500000f) {
                                    if (x[6] <= 86.445797f) {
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
                            if (x[0] <= 1.857441f) {
                                if (x[4] <= 220.820900f) {
                                    if (x[5] <= 218.984871f) {
                                        if (x[2] <= 137.665108f) {
                                            if (x[5] <= 199.997475f) {
                                                if (x[1] <= 34.500000f) {
                                                    if (x[0] <= 1.324907f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 84.761051f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[2] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[1] <= 46.261593f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 237.955147f) {
                                                if (x[5] <= 35.084890f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[1] <= 120.813721f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.390156f) {
                                                    if (x[0] <= 1.167359f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 201.490967f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 332.284210f) {
                                            if (x[5] <= 418.958435f) {
                                                if (x[5] <= 335.406113f) {
                                                    if (x[0] <= 1.411935f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 310.938065f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.202375f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[4] <= 154.903709f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[6] <= 55.277384f) {
                                                if (x[3] <= 378.628220f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 176.022163f) {
                                                    if (x[1] <= 164.676048f) {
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
                                    if (x[3] <= 380.935883f) {
                                        if (x[5] <= 362.693970f) {
                                            if (x[4] <= 311.506821f) {
                                                if (x[3] <= 88.537922f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[5] <= 121.557678f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 280.171677f) {
                                                    if (x[2] <= 218.014160f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 187.935455f) {
                                                if (x[4] <= 339.595871f) {
                                                    if (x[5] <= 585.594330f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.272600f) {
                                                    if (x[5] <= 557.985016f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 503.403015f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[6] <= 38.595972f) {
                                            if (x[0] <= 1.284031f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 285.993149f) {
                                                if (x[2] <= 335.613800f) {
                                                    if (x[6] <= 56.748915f) {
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
                                    }
                                }
                            } else {
                                if (x[1] <= 42.167858f) {
                                    if (x[0] <= 1.977132f) {
                                        votes[1] += 1;
                                    } else {
                                        votes[1] += 1;
                                    }
                                } else {
                                    if (x[6] <= 78.207195f) {
                                        if (x[0] <= 1.983836f) {
                                            if (x[0] <= 1.919253f) {
                                                if (x[1] <= 148.801125f) {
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
                        // tree #23
                        if (x[6] <= 84.984165f) {
                            if (x[4] <= 220.414040f) {
                                if (x[2] <= 33.056252f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[3] <= 327.106598f) {
                                        if (x[0] <= 1.876992f) {
                                            if (x[2] <= 165.638275f) {
                                                if (x[5] <= 200.162819f) {
                                                    if (x[3] <= 199.479614f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 64.155575f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.564777f) {
                                                    if (x[5] <= 199.454933f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 248.548264f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 82.877014f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[5] <= 47.676907f) {
                                                    votes[1] += 1;
                                                } else {
                                                    votes[1] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.506799f) {
                                            if (x[3] <= 378.628220f) {
                                                if (x[3] <= 360.793564f) {
                                                    if (x[6] <= 45.933252f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 440.417786f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            votes[3] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[0] <= 1.309731f) {
                                    if (x[3] <= 313.151535f) {
                                        if (x[1] <= 95.894905f) {
                                            if (x[0] <= 1.212313f) {
                                                votes[5] += 1;
                                            } else {
                                                if (x[2] <= 89.040520f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 369.649063f) {
                                                if (x[4] <= 389.904572f) {
                                                    if (x[2] <= 326.319824f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 199.326485f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.172703f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[2] <= 263.928009f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 257.644760f) {
                                            if (x[2] <= 263.363708f) {
                                                if (x[6] <= 46.908165f) {
                                                    if (x[2] <= 193.721565f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.229943f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 435.440536f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.895158f) {
                                        if (x[1] <= 126.764904f) {
                                            if (x[4] <= 281.780289f) {
                                                if (x[2] <= 153.340607f) {
                                                    if (x[3] <= 195.905350f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 291.889267f) {
                                                    if (x[2] <= 139.930504f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[0] <= 1.561139f) {
                                                if (x[6] <= 74.011559f) {
                                                    if (x[4] <= 460.281876f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[3] <= 188.719170f) {
                                                    if (x[5] <= 222.144577f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 279.527252f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 128.053951f) {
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
                        // tree #24
                        if (x[1] <= 15.500000f) {
                            if (x[5] <= 198.429756f) {
                                if (x[6] <= 85.201633f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            } else {
                                votes[0] += 1;
                            }
                        } else {
                            if (x[0] <= 1.888841f) {
                                if (x[5] <= 228.306152f) {
                                    if (x[3] <= 213.812538f) {
                                        if (x[1] <= 34.500000f) {
                                            if (x[4] <= 210.291794f) {
                                                if (x[6] <= 87.179398f) {
                                                    votes[2] += 1;
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                votes[2] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 199.997475f) {
                                                if (x[6] <= 84.980587f) {
                                                    if (x[3] <= 181.822800f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 260.291115f) {
                                                    if (x[2] <= 185.631065f) {
                                                        votes[2] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.152953f) {
                                            if (x[0] <= 1.136278f) {
                                                if (x[3] <= 361.399475f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 328.334610f) {
                                                if (x[3] <= 390.278061f) {
                                                    if (x[2] <= 208.405502f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 66.913948f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[2] <= 150.689980f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[3] <= 373.790161f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 347.503769f) {
                                        if (x[3] <= 369.745483f) {
                                            if (x[0] <= 1.211616f) {
                                                if (x[3] <= 155.764122f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[4] <= 152.397751f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 334.910294f) {
                                                    if (x[1] <= 96.580715f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 199.665848f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 620.337555f) {
                                                if (x[3] <= 420.090851f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 99.277802f) {
                                            votes[5] += 1;
                                        } else {
                                            if (x[4] <= 386.442642f) {
                                                if (x[0] <= 1.278512f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[4] <= 360.137527f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.238508f) {
                                                    if (x[5] <= 440.670212f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 219.688232f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[4] <= 54.987698f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[5] <= 62.203264f) {
                                        if (x[0] <= 2.043414f) {
                                            votes[1] += 1;
                                        } else {
                                            votes[1] += 1;
                                        }
                                    } else {
                                        if (x[0] <= 1.980215f) {
                                            if (x[2] <= 302.790955f) {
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
                        // tree #25
                        if (x[1] <= 15.063007f) {
                            if (x[1] <= 10.500000f) {
                                if (x[4] <= 52.705849f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                if (x[5] <= 51.023417f) {
                                    if (x[6] <= 80.705112f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                } else {
                                    if (x[1] <= 14.500000f) {
                                        if (x[4] <= 203.094299f) {
                                            if (x[5] <= 81.902061f) {
                                                if (x[0] <= 1.390652f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            } else {
                                                if (x[6] <= 78.122883f) {
                                                    votes[0] += 1;
                                                } else {
                                                    votes[0] += 1;
                                                }
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    } else {
                                        if (x[5] <= 141.681915f) {
                                            if (x[3] <= 130.081047f) {
                                                votes[0] += 1;
                                            } else {
                                                votes[0] += 1;
                                            }
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            if (x[3] <= 326.891815f) {
                                if (x[5] <= 258.119263f) {
                                    if (x[2] <= 173.823441f) {
                                        if (x[3] <= 223.921158f) {
                                            if (x[4] <= 245.624260f) {
                                                if (x[6] <= 84.821243f) {
                                                    if (x[0] <= 1.975258f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    votes[2] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 281.512466f) {
                                                    votes[1] += 1;
                                                } else {
                                                    if (x[5] <= 216.598549f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 153.599785f) {
                                                votes[1] += 1;
                                            } else {
                                                if (x[1] <= 102.920261f) {
                                                    if (x[6] <= 51.792107f) {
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
                                        if (x[1] <= 107.945896f) {
                                            if (x[2] <= 184.679443f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[3] <= 202.129120f) {
                                                if (x[4] <= 265.932404f) {
                                                    if (x[5] <= 195.496315f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 173.192513f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 119.139866f) {
                                                    if (x[4] <= 256.260468f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[6] <= 72.760445f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    }
                                } else {
                                    if (x[5] <= 404.777161f) {
                                        if (x[6] <= 66.203346f) {
                                            if (x[4] <= 358.847900f) {
                                                if (x[5] <= 318.812698f) {
                                                    if (x[0] <= 1.274127f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 127.339901f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                votes[6] += 1;
                                            }
                                        } else {
                                            if (x[0] <= 1.413986f) {
                                                if (x[1] <= 197.219582f) {
                                                    votes[5] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                votes[3] += 1;
                                            }
                                        }
                                    } else {
                                        if (x[1] <= 194.426109f) {
                                            if (x[0] <= 1.270851f) {
                                                if (x[2] <= 199.543030f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            } else {
                                                if (x[0] <= 1.465679f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[1] <= 127.877628f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 283.827393f) {
                                                if (x[3] <= 204.809906f) {
                                                    votes[3] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            } else {
                                                if (x[5] <= 537.047089f) {
                                                    if (x[3] <= 108.154430f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 267.983612f) {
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
                                if (x[4] <= 479.565567f) {
                                    if (x[3] <= 387.264725f) {
                                        if (x[0] <= 1.530279f) {
                                            if (x[2] <= 233.736053f) {
                                                if (x[6] <= 65.105236f) {
                                                    if (x[0] <= 1.253206f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            } else {
                                                if (x[4] <= 200.213829f) {
                                                    if (x[6] <= 52.583588f) {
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
                                    } else {
                                        if (x[3] <= 434.885330f) {
                                            if (x[1] <= 159.249786f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[0] <= 1.255033f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            votes[6] += 1;
                                        }
                                    }
                                } else {
                                    votes[5] += 1;
                                }
                            }
                        }
                        // tree #26
                        if (x[1] <= 15.500000f) {
                            if (x[4] <= 148.250633f) {
                                if (x[2] <= 15.465238f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[1] <= 11.500000f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[6] <= 82.149555f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[0] += 1;
                                        }
                                    }
                                }
                            } else {
                                if (x[6] <= 85.169689f) {
                                    votes[0] += 1;
                                } else {
                                    votes[2] += 1;
                                }
                            }
                        } else {
                            if (x[6] <= 84.671463f) {
                                if (x[3] <= 382.436279f) {
                                    if (x[5] <= 321.967728f) {
                                        if (x[2] <= 116.158649f) {
                                            if (x[5] <= 202.516586f) {
                                                if (x[0] <= 1.912397f) {
                                                    if (x[2] <= 88.000706f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 33.431494f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 226.915154f) {
                                                    votes[5] += 1;
                                                } else {
                                                    if (x[0] <= 1.379462f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 271.381577f) {
                                                if (x[5] <= 200.761116f) {
                                                    if (x[3] <= 238.976410f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 186.551010f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.217324f) {
                                                    if (x[4] <= 384.149994f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 173.465706f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[0] <= 1.363016f) {
                                            if (x[3] <= 330.761887f) {
                                                if (x[5] <= 440.170349f) {
                                                    if (x[5] <= 410.298584f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 200.978592f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 49.547634f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[6] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 189.902382f) {
                                                if (x[0] <= 1.481628f) {
                                                    votes[3] += 1;
                                                } else {
                                                    if (x[0] <= 1.608091f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[3] <= 333.928329f) {
                                                    if (x[0] <= 1.422930f) {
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
                                } else {
                                    if (x[1] <= 83.658760f) {
                                        votes[6] += 1;
                                    } else {
                                        if (x[6] <= 65.629089f) {
                                            if (x[0] <= 1.493373f) {
                                                if (x[4] <= 437.784180f) {
                                                    votes[6] += 1;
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
                        }
                        // tree #27
                        if (x[6] <= 85.002834f) {
                            if (x[1] <= 15.978451f) {
                                if (x[2] <= 26.063138f) {
                                    votes[0] += 1;
                                } else {
                                    votes[0] += 1;
                                }
                            } else {
                                if (x[5] <= 239.412727f) {
                                    if (x[4] <= 253.820358f) {
                                        if (x[2] <= 132.938156f) {
                                            if (x[5] <= 200.160309f) {
                                                if (x[6] <= 80.530926f) {
                                                    if (x[0] <= 1.975258f) {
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
                                        } else {
                                            if (x[1] <= 96.762810f) {
                                                if (x[5] <= 92.279068f) {
                                                    if (x[1] <= 80.759186f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 141.353790f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 79.771736f) {
                                                    if (x[2] <= 325.392929f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 126.852539f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[3] <= 387.264725f) {
                                            if (x[2] <= 214.354507f) {
                                                if (x[3] <= 175.197380f) {
                                                    if (x[4] <= 284.150772f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 236.962624f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 72.150639f) {
                                                    if (x[1] <= 159.236725f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[1] <= 266.138275f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[1] <= 63.421213f) {
                                        votes[5] += 1;
                                    } else {
                                        if (x[3] <= 317.760132f) {
                                            if (x[4] <= 391.802444f) {
                                                if (x[5] <= 395.374893f) {
                                                    if (x[4] <= 85.225910f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.201809f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[0] <= 1.272435f) {
                                                    votes[6] += 1;
                                                } else {
                                                    votes[5] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 385.189209f) {
                                                if (x[6] <= 39.844585f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[2] <= 440.093658f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 434.108444f) {
                                                    if (x[3] <= 423.720856f) {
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
                                }
                            }
                        } else {
                            votes[2] += 1;
                        }
                        // tree #28
                        if (x[6] <= 85.002834f) {
                            if (x[0] <= 1.915898f) {
                                if (x[2] <= 31.013381f) {
                                    votes[0] += 1;
                                } else {
                                    if (x[5] <= 317.635422f) {
                                        if (x[5] <= 199.001709f) {
                                            if (x[1] <= 81.196358f) {
                                                if (x[1] <= 57.297810f) {
                                                    if (x[0] <= 1.471645f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 94.124435f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 221.557655f) {
                                                    if (x[3] <= 199.494431f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 422.349426f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[3] <= 337.752579f) {
                                                if (x[1] <= 142.272217f) {
                                                    if (x[1] <= 113.494083f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 156.644455f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 421.262985f) {
                                                    if (x[0] <= 1.384800f) {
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
                                        if (x[3] <= 379.733215f) {
                                            if (x[5] <= 517.932648f) {
                                                if (x[1] <= 209.714943f) {
                                                    if (x[1] <= 126.062443f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 320.355484f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 750.146057f) {
                                                    if (x[3] <= 318.126190f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    votes[3] += 1;
                                                }
                                            }
                                        } else {
                                            if (x[5] <= 648.040588f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                }
                            } else {
                                if (x[2] <= 57.585293f) {
                                    votes[1] += 1;
                                } else {
                                    if (x[3] <= 238.298073f) {
                                        if (x[5] <= 48.486454f) {
                                            if (x[6] <= 55.561813f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[4] <= 96.480568f) {
                                                if (x[6] <= 73.135403f) {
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
                            votes[2] += 1;
                        }
                        // tree #29
                        if (x[2] <= 27.831264f) {
                            if (x[0] <= 1.507735f) {
                                if (x[0] <= 1.401586f) {
                                    if (x[3] <= 50.040703f) {
                                        votes[0] += 1;
                                    } else {
                                        if (x[6] <= 82.622730f) {
                                            votes[0] += 1;
                                        } else {
                                            votes[2] += 1;
                                        }
                                    }
                                } else {
                                    if (x[6] <= 85.006260f) {
                                        votes[0] += 1;
                                    } else {
                                        votes[2] += 1;
                                    }
                                }
                            } else {
                                if (x[3] <= 166.466934f) {
                                    if (x[4] <= 208.651352f) {
                                        if (x[2] <= 25.830913f) {
                                            if (x[6] <= 82.677788f) {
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
                                    if (x[2] <= 23.976500f) {
                                        if (x[2] <= 19.529931f) {
                                            votes[0] += 1;
                                        } else {
                                            if (x[2] <= 21.026393f) {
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
                            if (x[6] <= 84.821243f) {
                                if (x[0] <= 1.838300f) {
                                    if (x[3] <= 384.562027f) {
                                        if (x[2] <= 149.745667f) {
                                            if (x[4] <= 224.339417f) {
                                                if (x[2] <= 90.957455f) {
                                                    if (x[6] <= 68.447330f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 96.940643f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[4] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[6] <= 44.934195f) {
                                                    if (x[4] <= 337.533234f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[2] <= 108.673222f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 217.289108f) {
                                                if (x[0] <= 1.565403f) {
                                                    if (x[3] <= 185.036240f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 267.005966f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 340.308670f) {
                                                    if (x[6] <= 63.839117f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[3] <= 199.118019f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        if (x[5] <= 188.212677f) {
                                            if (x[2] <= 119.269970f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[1] <= 226.230110f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[6] <= 60.843870f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 434.701630f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[4] <= 260.481461f) {
                                        if (x[2] <= 81.857471f) {
                                            if (x[5] <= 138.596092f) {
                                                votes[1] += 1;
                                            } else {
                                                votes[1] += 1;
                                            }
                                        } else {
                                            if (x[5] <= 236.997490f) {
                                                if (x[5] <= 88.045132f) {
                                                    if (x[0] <= 1.986508f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.983836f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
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
                        // tree #30
                        if (x[6] <= 84.980587f) {
                            if (x[2] <= 31.453215f) {
                                votes[0] += 1;
                            } else {
                                if (x[4] <= 221.234406f) {
                                    if (x[3] <= 247.497169f) {
                                        if (x[6] <= 79.981197f) {
                                            if (x[1] <= 121.807236f) {
                                                if (x[0] <= 1.871478f) {
                                                    if (x[3] <= 200.884476f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.975258f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 335.075073f) {
                                                    if (x[2] <= 218.499245f) {
                                                        votes[4] += 1;
                                                    } else {
                                                        votes[1] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 146.202446f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            votes[4] += 1;
                                        }
                                    } else {
                                        if (x[3] <= 386.935318f) {
                                            if (x[5] <= 312.667923f) {
                                                if (x[6] <= 41.351923f) {
                                                    if (x[4] <= 139.493523f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[1] <= 116.581539f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[5] <= 533.696259f) {
                                                    if (x[2] <= 313.343643f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                } else {
                                                    if (x[0] <= 1.412174f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[2] <= 126.251125f) {
                                                votes[6] += 1;
                                            } else {
                                                votes[6] += 1;
                                            }
                                        }
                                    }
                                } else {
                                    if (x[0] <= 1.895158f) {
                                        if (x[3] <= 380.774185f) {
                                            if (x[1] <= 122.703205f) {
                                                if (x[2] <= 152.109665f) {
                                                    if (x[6] <= 44.334017f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                } else {
                                                    if (x[4] <= 292.489273f) {
                                                        votes[1] += 1;
                                                    } else {
                                                        votes[5] += 1;
                                                    }
                                                }
                                            } else {
                                                if (x[4] <= 428.437439f) {
                                                    if (x[3] <= 134.592461f) {
                                                        votes[3] += 1;
                                                    } else {
                                                        votes[3] += 1;
                                                    }
                                                } else {
                                                    if (x[5] <= 248.600433f) {
                                                        votes[5] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        } else {
                                            if (x[4] <= 239.050995f) {
                                                votes[6] += 1;
                                            } else {
                                                if (x[3] <= 404.826004f) {
                                                    votes[6] += 1;
                                                } else {
                                                    if (x[2] <= 125.750168f) {
                                                        votes[6] += 1;
                                                    } else {
                                                        votes[6] += 1;
                                                    }
                                                }
                                            }
                                        }
                                    } else {
                                        votes[1] += 1;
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
