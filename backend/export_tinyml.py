import os
import joblib
import numpy as np


def print_economic_analysis():
    """
    Economic Viability Analysis Module
    Demonstrates the cost-effectiveness of TinyML-powered edge sensors
    compared to traditional monitoring stations.
    """
    print("\n" + "=" * 50)
    print("SourceSense Economic Viability Analysis")
    print("=" * 50)

    traditional_cost = 25000  # USD per station
    tinyml_node_cost = 150    # USD per edge node

    node_ratio = int(traditional_cost / tinyml_node_cost)

    print("[Cost Comparison per Unit]")
    print(f"Traditional CAAQMS Station:   ${traditional_cost:,}")
    print(f"SourceSense TinyML Node:      ${tinyml_node_cost:,}")
    print(f"-> Cost Reduction Factor:     {node_ratio}x")

    print("\n[Bandwidth & Cloud Savings]")
    raw_bandwidth_mb = 100 * 30
    tinyml_bandwidth_mb = 2 * 30

    print(f"Traditional IoT (Raw Data):   {raw_bandwidth_mb} MB / month")
    print(f"TinyML Edge Processing:       {tinyml_bandwidth_mb} MB / month")
    print(f"-> Bandwidth Savings:         {100 - (tinyml_bandwidth_mb / raw_bandwidth_mb) * 100:.1f}%")

    print("\n[Deployment Scale]")
    budget = 100000
    print(f"With a city budget of ${budget:,}:")
    print(f"- You can deploy {int(budget / traditional_cost)} Traditional Stations")
    print(f"- You can deploy {int(budget / tinyml_node_cost)} SourceSense Nodes")
    print("=" * 50 + "\n")


def _export_tree_cpp(tree, tree_idx: int, indent: str = "                        ") -> list[str]:
    """Recursively serialize a single scikit-learn DecisionTreeClassifier node into C++ if/else votes."""
    t = tree.tree_
    lines = [f"{indent}// tree #{tree_idx + 1}"]

    def recurse(node_id: int, pad: str):
        feature = t.feature[node_id]
        if feature < 0:  # leaf node
            cls_idx = int(np.argmax(t.value[node_id][0]))
            lines.append(f"{pad}votes[{cls_idx}] += 1;")
            return

        threshold = float(t.threshold[node_id])
        lines.append(f"{pad}if (x[{feature}] <= {threshold:.6f}f) {{")
        recurse(int(t.children_left[node_id]), pad + "    ")
        lines.append(f"{pad}}} else {{")
        recurse(int(t.children_right[node_id]), pad + "    ")
        lines.append(f"{pad}}}")

    recurse(0, indent)
    return lines


def port_random_forest_to_cpp(model, class_map: dict[int, str]) -> str:
    """
    Export a scikit-learn RandomForestClassifier to an Eloquent::ML::Port::RandomForest
    C++ header file compatible with ESP32 Arduino firmware.
    """
    try:
        from micromlgen import port
        return port(model, classmap=class_map)
    except ImportError:
        pass

    n_classes = len(class_map)
    n_features = getattr(model, "n_features_in_", 7)
    lines = [
        "#pragma once",
        "#include <cstdint>",
        "",
        f"// Auto-generated 7-feature RandomForest ({len(model.estimators_)} trees, {n_classes} classes)",
        "// Feature order: [pm10_pm25_ratio, pm2_5, pm10, MQ2, MQ7, MQ135, humidity]",
        "namespace Eloquent {",
        "    namespace ML {",
        "        namespace Port {",
        "            class RandomForest {",
        "                public:",
        "                    int predict(float *x) {",
        f"                        uint16_t votes[{n_classes}] = {{ 0 }};",
    ]

    for idx, estimator in enumerate(model.estimators_):
        lines.extend(_export_tree_cpp(estimator, idx))

    lines.extend([
        "                        int maxIdx = 0;",
        f"                        for (int i = 1; i < {n_classes}; i++) {{",
        "                            if (votes[i] > votes[maxIdx]) maxIdx = i;",
        "                        }",
        "                        return maxIdx;",
        "                    }",
        "",
        "                    const char* predictLabel(float *x) {",
        "                        return idxToLabel(predict(x));",
        "                    }",
        "",
        "                    const char* idxToLabel(uint8_t classIdx) {",
        "                        switch (classIdx) {",
    ])

    for idx, label in class_map.items():
        lines.append(f'                            case {idx}: return "{label}";')

    lines.extend([
        '                            default: return "unknown";',
        "                        }",
        "                    }",
        "            };",
        "        }",
        "    }",
        "}",
        "",
    ])
    return "\n".join(lines)


if __name__ == "__main__":
    print_economic_analysis()

    model_path = os.path.join(os.path.dirname(__file__), "app", "ml", "model.pkl")

    # Retrain fresh 7-feature model before exporting
    from pathlib import Path
    from app.ml.train_classifier import train_and_save, train_edge_model

    print("Training 7-feature RandomForest model (MQ2, MQ7, MQ135 + PM + Humidity)...")
    train_and_save(Path(model_path))
    print("Training the compact ESP32 forest from the same rows...")
    model = train_edge_model(Path(model_path).parent / "model_card.json")

    class_map = {i: str(cls) for i, cls in enumerate(model.classes_)}
    print(f"Class mapping: {class_map}")
    print("Porting model to C++...")
    c_code = port_random_forest_to_cpp(model, class_map)

    # The Arduino IDE requires a sketch to live in a folder with the same name.
    # Both sketches share the same model: EdgeNode/ (main firmware) and
    # EdgeNode_BandwidthSaver/ (low-bandwidth variant).
    out_dirs = [
        os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "edge_device", "EdgeNode")),
        os.path.abspath(os.path.join(os.path.dirname(__file__), "..", "edge_device", "EdgeNode_BandwidthSaver")),
    ]
    for out_dir in out_dirs:
        os.makedirs(out_dir, exist_ok=True)
        out_file = os.path.join(out_dir, "model.h")
        with open(out_file, "w", encoding="utf-8") as f:
            f.write(c_code)
        print(f"Successfully exported 7-feature TinyML model ({len(c_code):,} bytes) to {out_file}.")
