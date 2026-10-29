"""Apply the explicitly requested square Z35 tire setup after asset extraction."""
from pathlib import Path
import xml.etree.ElementTree as ET

def prepare(path):
    parser=ET.XMLParser(target=ET.TreeBuilder(insert_comments=True))
    tree=ET.parse(path,parser=parser)
    root=tree.getroot()
    names=['tire width','tire height-width ratio','rim diameter','inertia','stiffness']
    for side in ['Right','Left']:
        front=root.find(f"section[@name='Front {side} Wheel']")
        rear=root.find(f"section[@name='Rear {side} Wheel']")
        assert front is not None and rear is not None
        assert float(front.find("attnum[@name='tire width']").get('val'))==245
        for name in names:
            src=front.find(f"attnum[@name='{name}']")
            dst=rear.find(f"attnum[@name='{name}']")
            assert src is not None and dst is not None,name
            dst.attrib.clear();dst.attrib.update(src.attrib)
    # Preserve toe, camber, suspension, engine and differential settings.
    tree.write(path,encoding='utf-8',xml_declaration=True)
    print('Z35: matching 245mm front/rear tire geometry, stiffness and wheel inertia; differential unchanged.')

if __name__=='__main__':
    import sys
    prepare(Path(sys.argv[1]))
